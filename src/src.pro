TARGET = nemofolderlistmodel
PLUGIN_IMPORT_PATH = org/nemomobile/folderlistmodel

TEMPLATE = lib
QT = core qml gui quick widgets
CONFIG += qt plugin hide_symbols

target.path = $$[QT_INSTALL_QML]/$$PLUGIN_IMPORT_PATH
qmldir.path +=  $$[QT_INSTALL_QML]/$$$$PLUGIN_IMPORT_PATH

qmldir.files += $$_PRO_FILE_PWD_/qmldir

INSTALLS += target
INSTALLS += qmldir

INCLUDEPATH  += trash disk smb net

SOURCES += cleanurl.cpp \
           clipboard.cpp \
           diriteminfo.cpp \
           dirmodel.cpp \
           dirselection.cpp \
           externalfswatcher.cpp \
           filecompare.cpp \
           filesystemaction.cpp \
           fmutil.cpp \
           imageprovider.cpp \
           iorequest.cpp \
           iorequestworker.cpp \
           ioworkerthread.cpp \
           location.cpp \
           locationitemdir.cpp \
           locationitemdiriterator.cpp \
           locationitemfile.cpp \
           locationsfactory.cpp \
           locationurl.cpp \
           networklistworker.cpp \
           networklocation.cpp \
           plugin.cpp \
           urliteminfo.cpp


HEADERS += cleanurl.h \
           clipboard.h \
           diritemabstractlistmodel.h \
           diriteminfo.h \
           dirmodel.h \
           dirselection.h \
           externalfswatcher.h \
           filecompare.h \
           filesystemaction.h \
           fmutil.h \
           imageprovider.h \
           iorequest.h \
           iorequestworker.h \
           ioworkerthread.h \
           location.h \
           locationitemdir.h \
           locationitemdiriterator.h \
           locationitemfile.h \
           locationsfactory.h \
           locationurl.h \
           networklistworker.h \
           networklocation.h \
           plugin.h \
           urliteminfo.h


SOURCES += trash/qtrashdir.cpp \
           trash/trashiteminfo.cpp \
           trash/qtrashutilinfo.cpp \
           trash/trashlocation.cpp

HEADERS += trash/qtrashdir.h \
           trash/trashiteminfo.h \
           trash/qtrashutilinfo.h \
           trash/trashlocation.h

SOURCES += disk/disklocation.cpp \
           disk/disklocationitemdiriterator.cpp \
           disk/disklocationitemfile.cpp \
           disk/disklocationitemdir.cpp

HEADERS += disk/disklocation.h \
           disk/disklocationitemdiriterator.h \
           disk/disklocationitemfile.h \
           disk/disklocationitemdir.h

SOURCES += net/netutil.cpp \
           net/netauthenticationdata.cpp

HEADERS += net/netutil.h  \
           net/netauthenticationdata.h

SOURCES += smb/smblocation.cpp \
           smb/smblocationauthentication.cpp \

HEADERS += smb/smblocation.h \
           smb/smblocationauthentication.h

include ($$PWD/smb/qsambaclient/qsambaclient.pri)

