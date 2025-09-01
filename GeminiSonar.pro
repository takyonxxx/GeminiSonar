QT += core widgets gui openglwidgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = GeminiSDKGuiApp
VERSION = 1.0.0
TEMPLATE = app

CONFIG += c++17

# Source files
SOURCES += $$files($$PWD/*.cpp)
HEADERS += $$files($$PWD/*.h)
FORMS += $$files($$PWD/*.ui)

# Resource file for icons
RESOURCES += resources.qrc

GEMINI_SDK_PATH = $$PWD
GEMINI_SDK_LIB_PATH = $$GEMINI_SDK_PATH/libs
GEMINI_SDK_BIN_PATH = $$GEMINI_SDK_PATH/bin

# Set Boost root 1.68
BOOST_ROOT = "C:\boost_1_68_0"

# Windows-specific configurations
win32 {
    LIBS += -lopengl32 -lglu32

    QMAKE_LFLAGS += /ignore:4099

    # Set Qt path for Windows (adjust if necessary)
    QTDIR = D:/Qt/6.6.3/msvc2019_64
    PATH += $$QTDIR/bin

    # Deployment
    CONFIG += embed_manifest_exe
    DESTDIR = $$OUT_PWD/release
    copydata.commands = $(COPY_DIR) $$shell_path($$GEMINI_SDK_BIN_PATH) $$shell_path($$DESTDIR)
    first.depends = $(first) copydata
    export(first.depends)
    export(copydata.commands)
    QMAKE_EXTRA_TARGETS += first copydata

    DEFINES += QT_DEPRECATED_WARNINGS
    DEFINES += ECDLOGDATATYPES_LIBRARY
    DEFINES += _ECD_LOGGER_

    # Include paths
    INCLUDEPATH += \
        $$PWD \
        $$GEMINI_SDK_PATH/include \
        $$BOOST_ROOT

    # Gemini SDK libraries (static linking)
    LIBS += \
        $$GEMINI_SDK_LIB_PATH/ECDLogDataTypes/Windows/x64/Release/ECDLogDataTypes.lib \
        $$GEMINI_SDK_LIB_PATH/MathsLib/Windows/x64/Release/MathsLib.lib \
        $$GEMINI_SDK_LIB_PATH/GenesisSerializer/Windows/x64/Release/GenesisSerializer.lib \
        $$GEMINI_SDK_LIB_PATH/Svs5SeqLib/Windows/x64/Release/Svs5SeqLib.lib \
        $$GEMINI_SDK_LIB_PATH/GeminiComms/Windows/x64/Release/GeminiComms.lib

    LIBS += -L$$BOOST_ROOT/lib64-msvc-14.1
    LIBS += -lboost_serialization-vc141-mt-x64-1_68
}
