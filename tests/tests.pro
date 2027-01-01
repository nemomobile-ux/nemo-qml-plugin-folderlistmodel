TEMPLATE = app
TARGET = tst_dirmodel
QT = core testlib
CONFIG += testcase no_testcase_installs

INCLUDEPATH += ../src

SOURCES += tst_dirmodel.cpp \
           ../src/dirmodel.cpp \
           ../src/iorequest.cpp \
           ../src/iorequestworker.cpp \
           ../src/ioworkerthread.cpp

HEADERS += ../src/dirmodel.h \
           ../src/iorequest.h \
           ../src/iorequestworker.h \
           ../src/ioworkerthread.h
