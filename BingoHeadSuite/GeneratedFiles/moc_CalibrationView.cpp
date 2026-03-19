/****************************************************************************
** Meta object code from reading C++ file 'CalibrationView.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/CalibrationView.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CalibrationView.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CalibrationView_t {
    QByteArrayData data[27];
    char stringdata0[335];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CalibrationView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CalibrationView_t qt_meta_stringdata_CalibrationView = {
    {
QT_MOC_LITERAL(0, 0, 15), // "CalibrationView"
QT_MOC_LITERAL(1, 16, 12), // "showSettings"
QT_MOC_LITERAL(2, 29, 0), // ""
QT_MOC_LITERAL(3, 30, 7), // "onStart"
QT_MOC_LITERAL(4, 38, 9), // "onCompute"
QT_MOC_LITERAL(5, 48, 6), // "onSave"
QT_MOC_LITERAL(6, 55, 9), // "onAnalyze"
QT_MOC_LITERAL(7, 65, 8), // "onBrowse"
QT_MOC_LITERAL(8, 74, 14), // "onOpenSettings"
QT_MOC_LITERAL(9, 89, 8), // "onLevels"
QT_MOC_LITERAL(10, 98, 1), // "l"
QT_MOC_LITERAL(11, 100, 1), // "r"
QT_MOC_LITERAL(12, 102, 6), // "onTime"
QT_MOC_LITERAL(13, 109, 2), // "ms"
QT_MOC_LITERAL(14, 112, 7), // "onError"
QT_MOC_LITERAL(15, 120, 3), // "msg"
QT_MOC_LITERAL(16, 124, 22), // "onPortAudioStreamError"
QT_MOC_LITERAL(17, 147, 14), // "onStateChanged"
QT_MOC_LITERAL(18, 162, 9), // "recording"
QT_MOC_LITERAL(19, 172, 12), // "onRefChanged"
QT_MOC_LITERAL(20, 185, 16), // "onDutModeChanged"
QT_MOC_LITERAL(21, 202, 15), // "onSourceChanged"
QT_MOC_LITERAL(22, 218, 26), // "onCalibrationSineF0Changed"
QT_MOC_LITERAL(23, 245, 1), // "v"
QT_MOC_LITERAL(24, 247, 29), // "onCalibrationSineSweepChanged"
QT_MOC_LITERAL(25, 277, 25), // "onCalibrationAmpDbChanged"
QT_MOC_LITERAL(26, 303, 31) // "onCalibrationDurationSecChanged"

    },
    "CalibrationView\0showSettings\0\0onStart\0"
    "onCompute\0onSave\0onAnalyze\0onBrowse\0"
    "onOpenSettings\0onLevels\0l\0r\0onTime\0"
    "ms\0onError\0msg\0onPortAudioStreamError\0"
    "onStateChanged\0recording\0onRefChanged\0"
    "onDutModeChanged\0onSourceChanged\0"
    "onCalibrationSineF0Changed\0v\0"
    "onCalibrationSineSweepChanged\0"
    "onCalibrationAmpDbChanged\0"
    "onCalibrationDurationSecChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CalibrationView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      19,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  109,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,  110,    2, 0x08 /* Private */,
       4,    0,  111,    2, 0x08 /* Private */,
       5,    0,  112,    2, 0x08 /* Private */,
       6,    0,  113,    2, 0x08 /* Private */,
       7,    0,  114,    2, 0x08 /* Private */,
       8,    0,  115,    2, 0x08 /* Private */,
       9,    2,  116,    2, 0x08 /* Private */,
      12,    1,  121,    2, 0x08 /* Private */,
      14,    1,  124,    2, 0x08 /* Private */,
      16,    1,  127,    2, 0x08 /* Private */,
      17,    1,  130,    2, 0x08 /* Private */,
      19,    0,  133,    2, 0x08 /* Private */,
      20,    0,  134,    2, 0x08 /* Private */,
      21,    0,  135,    2, 0x08 /* Private */,
      22,    1,  136,    2, 0x08 /* Private */,
      24,    1,  139,    2, 0x08 /* Private */,
      25,    1,  142,    2, 0x08 /* Private */,
      26,    1,  145,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Float, QMetaType::Float,   10,   11,
    QMetaType::Void, QMetaType::LongLong,   13,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void, QMetaType::Bool,   18,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,   23,
    QMetaType::Void, QMetaType::Int,   23,
    QMetaType::Void, QMetaType::Double,   23,
    QMetaType::Void, QMetaType::Double,   23,

       0        // eod
};

void CalibrationView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CalibrationView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showSettings(); break;
        case 1: _t->onStart(); break;
        case 2: _t->onCompute(); break;
        case 3: _t->onSave(); break;
        case 4: _t->onAnalyze(); break;
        case 5: _t->onBrowse(); break;
        case 6: _t->onOpenSettings(); break;
        case 7: _t->onLevels((*reinterpret_cast< float(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 8: _t->onTime((*reinterpret_cast< qint64(*)>(_a[1]))); break;
        case 9: _t->onError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: _t->onPortAudioStreamError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 11: _t->onStateChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 12: _t->onRefChanged(); break;
        case 13: _t->onDutModeChanged(); break;
        case 14: _t->onSourceChanged(); break;
        case 15: _t->onCalibrationSineF0Changed((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 16: _t->onCalibrationSineSweepChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 17: _t->onCalibrationAmpDbChanged((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 18: _t->onCalibrationDurationSecChanged((*reinterpret_cast< double(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CalibrationView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CalibrationView::showSettings)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CalibrationView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CalibrationView.data,
    qt_meta_data_CalibrationView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CalibrationView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CalibrationView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CalibrationView.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CalibrationView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 19)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void CalibrationView::showSettings()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
