/****************************************************************************
** Meta object code from reading C++ file 'recordview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/recordview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'recordview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_RecordView_t {
    QByteArrayData data[15];
    char stringdata0[199];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_RecordView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_RecordView_t qt_meta_stringdata_RecordView = {
    {
QT_MOC_LITERAL(0, 0, 10), // "RecordView"
QT_MOC_LITERAL(1, 11, 12), // "showSettings"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 18), // "handleRecordButton"
QT_MOC_LITERAL(4, 44, 20), // "handleSettingsButton"
QT_MOC_LITERAL(5, 65, 14), // "onLevelsUpdate"
QT_MOC_LITERAL(6, 80, 4), // "left"
QT_MOC_LITERAL(7, 85, 5), // "right"
QT_MOC_LITERAL(8, 91, 16), // "onDurationUpdate"
QT_MOC_LITERAL(9, 108, 2), // "ms"
QT_MOC_LITERAL(10, 111, 19), // "onRecordingFinished"
QT_MOC_LITERAL(11, 131, 22), // "onPortAudioStreamError"
QT_MOC_LITERAL(12, 154, 3), // "msg"
QT_MOC_LITERAL(13, 158, 19), // "onAutoManualChanged"
QT_MOC_LITERAL(14, 178, 20) // "onCalibrationChanged"

    },
    "RecordView\0showSettings\0\0handleRecordButton\0"
    "handleSettingsButton\0onLevelsUpdate\0"
    "left\0right\0onDurationUpdate\0ms\0"
    "onRecordingFinished\0onPortAudioStreamError\0"
    "msg\0onAutoManualChanged\0onCalibrationChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_RecordView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   60,    2, 0x08 /* Private */,
       4,    0,   61,    2, 0x08 /* Private */,
       5,    2,   62,    2, 0x08 /* Private */,
       8,    1,   67,    2, 0x08 /* Private */,
      10,    0,   70,    2, 0x08 /* Private */,
      11,    1,   71,    2, 0x08 /* Private */,
      13,    0,   74,    2, 0x08 /* Private */,
      14,    1,   75,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Float, QMetaType::Float,    6,    7,
    QMetaType::Void, QMetaType::LongLong,    9,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   12,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,

       0        // eod
};

void RecordView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<RecordView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showSettings(); break;
        case 1: _t->handleRecordButton(); break;
        case 2: _t->handleSettingsButton(); break;
        case 3: _t->onLevelsUpdate((*reinterpret_cast< float(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 4: _t->onDurationUpdate((*reinterpret_cast< qint64(*)>(_a[1]))); break;
        case 5: _t->onRecordingFinished(); break;
        case 6: _t->onPortAudioStreamError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 7: _t->onAutoManualChanged(); break;
        case 8: _t->onCalibrationChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (RecordView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RecordView::showSettings)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject RecordView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_RecordView.data,
    qt_meta_data_RecordView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *RecordView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RecordView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_RecordView.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int RecordView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void RecordView::showSettings()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
