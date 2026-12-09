QT       += core gui opengl widgets openglwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    model/GameModel.cpp \
    model/ProjectileModel.cpp \
    model/PlayerModel.cpp \
    view/GLRenderer.cpp \
    view/ProjectileRenderer.cpp \
    view/EnvironmentRenderer.cpp \
    view/UIView.cpp \
    controller/GameController.cpp \
    controller/InputController.cpp \
    controller/HandController.cpp \
    backup/detecthand.cpp

HEADERS += \
    mainwindow.h \
    model/GameModel.h \
    model/ProjectileModel.h \
    model/PlayerModel.h \
    view/GLRenderer.h \
    view/ProjectileRenderer.h \
    view/EnvironmentRenderer.h \
    view/UIView.h \
    controller/GameController.h \
    controller/InputController.h \
    controller/HandController.h \
    backup/detecthand.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Add OpenGL libraries for Windows
win32 {
    LIBS += -lopengl32 -lglu32
}

INCLUDEPATH += /usr/local/include/opencv4

LIBS += -L/usr/local/lib \
    -lopencv_core \
    -lopencv_highgui \
    -lopencv_imgproc \
    -lopencv_imgcodecs \
    -lopencv_videoio \
    -lopencv_features2d \
    -lopencv_calib3d \
    -lopencv_objdetect

# Create a textures directory in the build directory and copy textures there
defineTest(copyToDestDir) {
    files = $$1
    dir = $$2
    # Replace slashes in Windows paths
    win32:dir = $$replace(dir, /, \\)
    
    for(file, files) {
        # Replace slashes in Windows paths
        win32:file = $$replace(file, /, \\)
        
        !win32 {
            QMAKE_POST_LINK += $(MKDIR) $$dir $$escape_expand(\\n\\t)
            QMAKE_POST_LINK += $(COPY_FILE) $$file $$dir $$escape_expand(\\n\\t)
        } else {
            QMAKE_POST_LINK += $(MKDIR) $$shell_quote($$dir) $$escape_expand(\\n\\t)
            QMAKE_POST_LINK += $(COPY_FILE) $$shell_quote($$file) $$shell_quote($$dir) $$escape_expand(\\n\\t)
        }
    }
    export(QMAKE_POST_LINK)
}

# Create textures directory if it doesn't exist yet
!exists($$PWD/textures/): {
    win32:system(mkdir $$PWD\\textures)
    else:system(mkdir -p $$PWD/textures)
}

# Copy palm.xml and main.mp4 to build directory if they exist
copyToDestDir($$PWD/palm.xml, $$OUT_PWD)
copyToDestDir($$PWD/main.mp4, $$OUT_PWD)
