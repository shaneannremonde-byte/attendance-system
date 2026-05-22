QT += core gui widgets sql

CONFIG += c++17 console

SOURCES += main.cpp \
           attendance.cpp

HEADERS += attendance.h

# Path to Qt includes (optional if Qt is in PATH)
INCLUDEPATH += C:/Qt/6.10.2/mingw_64/include
LIBS += -LC:/Qt/6.10.2/mingw_64/lib
