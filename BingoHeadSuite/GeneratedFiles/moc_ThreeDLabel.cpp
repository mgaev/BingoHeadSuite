/****************************************************************************
** Meta object code from reading C++ file 'ThreeDLabel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/ThreeDLabel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ThreeDLabel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ThreeDLabel_t {
    QByteArrayData data[14];
    char stringdata0[151];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ThreeDLabel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ThreeDLabel_t qt_meta_stringdata_ThreeDLabel = {
    {
QT_MOC_LITERAL(0, 0, 11), // "ThreeDLabel"
QT_MOC_LITERAL(1, 12, 7), // "clicked"
QT_MOC_LITERAL(2, 20, 0), // ""
QT_MOC_LITERAL(3, 21, 12), // "QMouseEvent*"
QT_MOC_LITERAL(4, 34, 4), // "text"
QT_MOC_LITERAL(5, 39, 9), // "baseColor"
QT_MOC_LITERAL(6, 49, 4), // "font"
QT_MOC_LITERAL(7, 54, 9), // "alignment"
QT_MOC_LITERAL(8, 64, 13), // "Qt::Alignment"
QT_MOC_LITERAL(9, 78, 14), // "rimWidthFactor"
QT_MOC_LITERAL(10, 93, 16), // "bevelWidthFactor"
QT_MOC_LITERAL(11, 110, 11), // "shadowAlpha"
QT_MOC_LITERAL(12, 122, 14), // "highlightAlpha"
QT_MOC_LITERAL(13, 137, 13) // "specularAlpha"

    },
    "ThreeDLabel\0clicked\0\0QMouseEvent*\0"
    "text\0baseColor\0font\0alignment\0"
    "Qt::Alignment\0rimWidthFactor\0"
    "bevelWidthFactor\0shadowAlpha\0"
    "highlightAlpha\0specularAlpha"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ThreeDLabel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
       9,   22, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   19,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    2,

 // properties: name, type, flags
       4, QMetaType::QString, 0x00095103,
       5, QMetaType::QColor, 0x00095103,
       6, QMetaType::QFont, 0x00095103,
       7, 0x80000000 | 8, 0x0009510b,
       9, QMetaType::QReal, 0x00095103,
      10, QMetaType::QReal, 0x00095103,
      11, QMetaType::Int, 0x00095103,
      12, QMetaType::Int, 0x00095103,
      13, QMetaType::Int, 0x00095103,

       0        // eod
};

void ThreeDLabel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ThreeDLabel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->clicked((*reinterpret_cast< QMouseEvent*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ThreeDLabel::*)(QMouseEvent * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeDLabel::clicked)) {
                *result = 0;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<ThreeDLabel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->text(); break;
        case 1: *reinterpret_cast< QColor*>(_v) = _t->baseColor(); break;
        case 2: *reinterpret_cast< QFont*>(_v) = _t->font(); break;
        case 3: *reinterpret_cast< Qt::Alignment*>(_v) = _t->alignment(); break;
        case 4: *reinterpret_cast< qreal*>(_v) = _t->rimWidthFactor(); break;
        case 5: *reinterpret_cast< qreal*>(_v) = _t->bevelWidthFactor(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->shadowAlpha(); break;
        case 7: *reinterpret_cast< int*>(_v) = _t->highlightAlpha(); break;
        case 8: *reinterpret_cast< int*>(_v) = _t->specularAlpha(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<ThreeDLabel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setText(*reinterpret_cast< QString*>(_v)); break;
        case 1: _t->setBaseColor(*reinterpret_cast< QColor*>(_v)); break;
        case 2: _t->setFont(*reinterpret_cast< QFont*>(_v)); break;
        case 3: _t->setAlignment(*reinterpret_cast< Qt::Alignment*>(_v)); break;
        case 4: _t->setRimWidthFactor(*reinterpret_cast< qreal*>(_v)); break;
        case 5: _t->setBevelWidthFactor(*reinterpret_cast< qreal*>(_v)); break;
        case 6: _t->setShadowAlpha(*reinterpret_cast< int*>(_v)); break;
        case 7: _t->setHighlightAlpha(*reinterpret_cast< int*>(_v)); break;
        case 8: _t->setSpecularAlpha(*reinterpret_cast< int*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject ThreeDLabel::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ThreeDLabel.data,
    qt_meta_data_ThreeDLabel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ThreeDLabel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ThreeDLabel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ThreeDLabel.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ThreeDLabel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 9;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void ThreeDLabel::clicked(QMouseEvent * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
