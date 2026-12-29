QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ../client/board.cpp \
    ../client/board_controller.cpp \
    ../client/board_view.cpp \
    ../client/client.cpp \
    ../client/friendslist_menu.cpp \
    ../client/game.cpp \
    ../client/game_menu.cpp \
    ../client/join_game_menu.cpp \
    ../client/main_menu.cpp \
    ../client/menu.cpp \
    ../client/menu_connection.cpp \
    ../client/move_management.cpp \
    ../client/player.cpp \
    ../client/ranking_menu.cpp \
    ../client/resume_game_menu.cpp \
    ../common/common.cpp \
    ../common/socketlib.cpp \
    gameWindow.cpp \
    generalwindow.cpp \
    main.cpp \
    mainwindow.cpp \
    menuwindow.cpp \


HEADERS += \
    abstractwindow.h \
    ../client/board.hpp \
    ../client/board_controller.hpp \
    ../client/board_view.hpp \
    ../client/client.hpp \
    ../client/friendslist_menu.hpp \
    ../client/game.hpp \
    ../client/game_menu.hpp \
    ../client/join_game_menu.hpp \
    ../client/main_menu.hpp \
    ../client/menu.hpp \
    ../client/menu_connection.hpp \
    ../client/move_management.hpp \
    ../client/player.hpp \
    ../client/ranking_menu.hpp \
    ../client/resume_game_menu.hpp \
    ../common/common.hpp \
    ../common/socketlib.hpp \
    constante.h \
    gameWindow.h \
    generalwindow.h \
    mainwindow.h \
    menuwindow.hpp \
    observer.hpp \


FORMS += \
    gameWindow.ui \
    mainwindow.ui \
    menuwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    image.qrc
