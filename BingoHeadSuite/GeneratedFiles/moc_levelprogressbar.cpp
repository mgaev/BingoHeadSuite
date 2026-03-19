/****************************************************************************
** Meta object code from reading C++ file 'levelprogressbar.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/levelprogressbar.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'levelprogressbar.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_LevelProgressBar_t {
    QByteArrayData data[8];
    char stringdata0[90];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_LevelProgressBar_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_LevelProgressBar_t qt_meta_stringdata_LevelProgressBar = {
    {
QT_MOC_LITERAL(0, 0, 16), // "LevelProgressBar"
QT_MOC_LITERAL(1, 17, 12), // "lowThreshold"
QT_MOC_LITERAL(2, 30, 13), // "highThreshold"
QT_MOC_LITERAL(3, 44, 8), // "lowColor"
QT_MOC_LITERAL(4, 53, 8), // "midColor"
QT_MOC_LITERAL(5, 62, 9), // "highColor"
QT_MOC_LITERAL(6, 72, 10), // "trackColor"
QT_MOC_LITERAL(7, 83, 6) // "radius"

    },
    "LevelProgressBar\0lowThreshold\0"
    "highThreshold\0lowColor\0midColor\0"
    "highColor\0trackColor\0radius"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_LevelProgressBar[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       7,   14, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // properties: name, type, flags
       1, QMetaType::Double, 0x00095103,
       2, QMetaType::Double, 0x00095103,
       3, QMetaType::QColor, 0x00095103,
       4, QMetaType::QColor, 0x00095103,
       5, QMetaType::QColor, 0x00095103,
       6, QMetaType::QColor, 0x00095103,
       7, QMetaType::Int, 0x00095103,

       0        // eod
};

void LevelProgressBar::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{

#ifndef QT_NO_PROPERTIES
    if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<LevelProgressBar *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< double*>(_v) = _t->lowThreshold(); break;
        case 1: *reinterpret_cast< double*>(_v) = _t->highThreshold(); break;
        case 2: *reinterpret_cast< QColor*>(_v) = _t->lowColor(); break;
        case 3: *reinterpret_cast< QColor*>(_v) = _t->midColor(); break;
        case 4: *reinterpret_cast< QColor*>(_v) = _t->highColor(); break;
        case 5: *reinterpret_cast< QColor*>(_v) = _t->trackColor(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->radius(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<LevelProgressBar *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setLowThreshold(*reinterpret_cast< double*>(_v)); break;
        case 1: _t->setHighThreshold(*reinterpret_cast< double*>(_v)); break;
        case 2: _t->setLowColor(*reinterpret_cast< QColor*>(_v)); break;
        case 3: _t->setMidColor(*reinterpret_cast< QColor*>(_v)); break;
        case 4: _t->setHighColor(*reinterpret_cast< QColor*>(_v)); break;
        case 5: _t->setTrackColor(*reinterpret_cast< QColor*>(_v)); break;
        case 6: _t->setRadius(*reinterpret_cast< int*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject LevelProgressBar::staticMetaObject = { {
    QMetaObject::SuperData::link<QProgressBar::staticMetaObject>(),
    qt_meta_stringdata_LevelProgressBar.data,
    qt_meta_data_LevelProgressBar,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *LevelProgressBar::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LevelProgressBar::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_LevelProgressBar.stringdata0))
        return static_cast<void*>(this);
    return QProgressBar::qt_metacast(_clname);
}

int LevelProgressBar::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QProgressBar::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    
#ifndef QT_NO_PROPERTIES
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 7;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
