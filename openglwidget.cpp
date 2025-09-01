#include "openglwidget.h"

#include <QtCore/QDebug>
#include <QtGui/QPainter>
#include <QtGui/QSurfaceFormat>
#include <QtGui/QOpenGLContext>
#include <QtGui/QWheelEvent>
#include <QOpenGLFramebufferObject>
#include <QStandardPaths>
#include <QDir>

#ifdef USE_GLES
#include <GLES3/gl3ext.h>
#else
#include <GL/gl.h>
#endif

#include <math.h>

OpenGLWidget::OpenGLWidget(QWidget *parent)
    :   QOpenGLWidget(parent)
    ,   m_zoom(1.0f)
    ,   m_enableWheelZoom(true)
    ,   m_drawGrid(true)
    ,   m_drawText(true)
    ,   m_glfLogger( true )
    ,   m_cleanupRender( false )
    ,   counter(0)
{

}

OpenGLWidget::~OpenGLWidget()
{
    cleanup();
}

void OpenGLWidget::setRange(double range)
{
}

double OpenGLWidget::getRange() const
{
    return 0.0;
}

void OpenGLWidget::clearImage()
{
    LockRenderer();
    m_cleanupRender = true;
    update();   // redraw request
    UnlockRenderer();
}

void OpenGLWidget::onSetZoom(float zoom)
{
    // clamp zoom values
    if (zoom < 0.5)
    {
        zoom = 0.5;
    }
    else if (3.0 < zoom)
    {
        zoom = 3.0;
    }

    m_zoom = zoom;

    update();
}

void OpenGLWidget::onGlfGeminiImage(const GLF::GLogTargetImage& image)
{
    m_glfLogger = true;    

    unsigned short deviceID = image.m_header.m_ciHeader.m_deviceID;
    if (deviceID != 0)
    {
        if (m_renderers.find(deviceID) == m_renderers.end())
        {
            // create the renderer...
            m_renderers[deviceID] = new GeminiRenderer();
            if (context())
            {
                m_renderers[deviceID]->initialiseGL(*context());
            }
        }
        m_renderers[deviceID]->setVertices(image);
        update();   // redraw request
    }

    saveImgToPNG(image);
}

void OpenGLWidget::saveImgToPNG(const GLF::GLogTargetImage& image)
{
    const auto& main = image.m_mainImage;
    if (!main.m_vecData || main.m_vecData->empty()) return;

    // Dimensions from SDK (polar grid: bearings × range)
    const int width  = int(main.m_uiEndBearing - main.m_uiStartBearing);
    const int height = int(main.m_uiEndRange);
    if (width <= 0 || height <= 0) return;

    auto& buf = *main.m_vecData;
    // If SDK gives a stride/pitch field, use that instead of 'width' here.
    const int strideBytes = width;  // bytes/row for 8-bit grayscale
    if (int(buf.size()) < height * strideBytes) return;

    // Wrap WITHOUT copying, then deep copy so buffer can be reused by SDK safely
    QImage wrapped(buf.data(), width, height, strideBytes, QImage::Format_Grayscale8);
    QImage grayscaleImg = wrapped.copy(); // deep copy

    // Create colored image using RGB32 format
    QImage coloredImg(width, height, QImage::Format_RGB32);

    // Apply blue-yellow color map to each pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Get grayscale value (0-255)
            uchar grayValue = grayscaleImg.pixelColor(x, y).red();

            // Convert to 0-1 range
            float intensity = grayValue / 255.0f;

            // Apply sonar-like color mapping
            QColor color = applySonarColorMap(intensity);
            coloredImg.setPixelColor(x, y, color);
        }
    }

    // Create SonarImage folder in standard desktop directory
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString sonarImageDir = QDir(desktopPath).absoluteFilePath("SonarImage");

    // Create the directory if it doesn't exist
    QDir dir;
    if (!dir.exists(sonarImageDir)) {
        dir.mkpath(sonarImageDir);
    }

    counter++;
    QString imagecount = QString::number(counter);
    const QString filename = QDir(sonarImageDir).filePath(QString("sonar_" + imagecount + ".png"));

    // Save colored image
    if (!coloredImg.save(filename)) {
        qDebug() << "Failed to save colored image:" << filename;
    } else {
        qDebug() << "Saved colored sonar image:" << filename << "Size:" << width << "x" << height;
    }
}

QColor OpenGLWidget::applySonarColorMap(float intensity)
{
    // Clamp intensity to 0-1 range
    intensity = qBound(0.0f, intensity, 1.0f);

    int red, green, blue;

    if (intensity < 0.15f) {
        // Reduced blue range - darker blue for low intensity (deep water/no return)
        red = 0;
        green = static_cast<int>(intensity * 6.67f * 80); // 0 to 80 (reduced green component)
        blue = static_cast<int>(150 + intensity * 6.67f * 105); // 150 to 255 (less intense blue)
    }
    else if (intensity < 0.35f) {
        // Shorter blue to cyan transition
        float t = (intensity - 0.15f) * 5; // 0 to 1
        red = static_cast<int>(t * 100); // Start adding red earlier
        green = static_cast<int>(80 + t * 175); // 80 to 255
        blue = static_cast<int>(255 * (1 - t * 0.6f)); // 255 to ~100 (reduce blue faster)
    }
    else if (intensity < 0.65f) {
        // Extended yellow range - cyan to yellow transition
        float t = (intensity - 0.35f) * 3.33f; // 0 to 1
        red = static_cast<int>(100 + t * 155); // 100 to 255
        green = 255;
        blue = static_cast<int>(100 * (1 - t)); // 100 to 0 (remove remaining blue)
    }
    else {
        // Extended yellow to bright yellow/white for high intensity
        float t = (intensity - 0.65f) * 2.86f; // 0 to 1
        red = 255;
        green = 255;
        blue = static_cast<int>(t * 150); // 0 to 150 (more yellow, less white)
    }

    return QColor(red, green, blue);
}

#ifdef _ECD_LOGGER_
void OpenGLWidget::onEcdGeminiImage(const CTgtImg& image)
{
    m_glfLogger = false;

    unsigned short deviceID = image.m_clTgtRec.m_clPing.m_sRx1;
    if (m_renderers.find(deviceID) == m_renderers.end())
    {
        // create the renderer...
        m_renderers[deviceID] = new GeminiRenderer();
        if (context())
        {
            m_renderers[deviceID]->initialiseGL(*context());
        }
    }
    m_renderers[deviceID]->setVertices(image);

    update();   // redraw request
}
#endif

void OpenGLWidget::initializeGL()
{
    // print the opengl version information
    QString info = ((context()->isOpenGLES()) ? "OpenGL ES " : "OpenGL ");
    info += QString::fromUtf8(reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    info += " " ;
    info += QString::fromUtf8(reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    info += " GLSL:" ;
    info += QString::fromUtf8(reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION)));
    info += " Format: " + QString("%1").arg(context()->format().version().first);
    info += "." ;
    info += QString("%1").arg(context()->format().version().second);
    qDebug() << info;

    emit(infoMessage(info));

    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &OpenGLWidget::cleanup);
}

void OpenGLWidget::paintGL()
{
    LockRenderer();
    if( m_cleanupRender )
    {
        cleanup();
        m_cleanupRender = false;
    }
    UnlockRenderer();

    QOpenGLContext& gl = *context();

    glEnable(GL_SCISSOR_TEST);

    // work out the number of rows/columns we need to put each renderer in its own viewport...
    double sonarCount = static_cast<double>(m_renderers.size());
    int columns = static_cast<int>(ceil(sqrt(sonarCount)));
    int rows = static_cast<int>(ceil(sonarCount / columns));
    if (height() > width())
    {
        int temp = rows;
        rows = columns;
        columns = temp;
    }

    // float view[4];
    // glGetFloatv(GL_VIEWPORT, view);

    auto it = m_renderers.begin();
    for (int y = 0; y < rows; y++)
    {
        // In OpenGL (0,0) is bottom left
        int ystart = height() - (((y + 1) * height()) / rows);
        int yend = height() - ((y * height()) / rows);
        for (int x = 0; x < columns; x++, it++)
        {
            if (it == m_renderers.end())
                break;

            int xstart = (x * width()) / columns;
            int xend = ((x + 1) * width()) / columns;
            glScissor(xstart, ystart, xend - xstart, yend - ystart);
            glViewport(xstart, ystart, xend - xstart, yend - ystart);

            // depending on the count we want to set a viewport and clip region for this sonar
            it->second->paintGL(gl, m_zoom, xend - xstart, yend - ystart, m_glfLogger, m_drawText, m_drawGrid);
        }
        if (it == m_renderers.end())
            break;
    }
}

void OpenGLWidget::resizeGL(int w, int h)
{
    static int height = 0;
    if (height != h)
    {
        emit(sizeChanged(w, h));
        height = h;
    }
}

void OpenGLWidget::wheelEvent(QWheelEvent* event)
{
    if (m_enableWheelZoom)
    {
        QPoint numDegrees = event->angleDelta() / 8;
        float zoomDelta = numDegrees.y() / 15.0f;
        onSetZoom(m_zoom + zoomDelta);
    }
    event->accept();
}

void OpenGLWidget::cleanup()
{
    makeCurrent();
    if (context() && (m_renderers.size() > 0))
    {
        QOpenGLContext& gl = *context();
        for (auto it = m_renderers.begin(); it != m_renderers.end(); it++)
        {
            it->second->cleanup(gl);
            delete it->second;
        }
        m_renderers.clear();
    }
    doneCurrent();
    counter = 0;
}


