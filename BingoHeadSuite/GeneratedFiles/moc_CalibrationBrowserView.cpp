/****************************************************************************
** Meta object code from reading C++ file 'CalibrationBrowserView.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/CalibrationBrowserView.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CalibrationBrowserView.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CalibrationBrowserView_t {
    QByteArrayData data[11];
    char stringdata0[145];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CalibrationBrowserView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CalibrationBrowserView_t qt_meta_stringdata_CalibrationBrowserView = {
    {
QT_MOC_LITERAL(0, 0, 22), // "CalibrationBrowserView"
QT_MOC_LITERAL(1, 23, 18), // "onGraphTypeChanged"
QT_MOC_LITERAL(2, 42, 0), // ""
QT_MOC_LITERAL(3, 43, 3), // "idx"
QT_MOC_LITERAL(4, 47, 24), // "onCalibrationItemChanged"
QT_MOC_LITERAL(5, 72, 16), // "QListWidgetItem*"
QT_MOC_LITERAL(6, 89, 4), // "item"
QT_MOC_LITERAL(7, 94, 27), // "onCalibrationCurrentChanged"
QT_MOC_LITERAL(8, 122, 3), // "row"
QT_MOC_LITERAL(9, 126, 10), // "onMinimize"
QT_MOC_LITERAL(10, 137, 7) // "onClose"

    },
    "CalibrationBrowserView\0onGraphTypeChanged\0"
    "\0idx\0onCalibrationItemChanged\0"
    "QListWidgetItem*\0item\0onCalibrationCurrentChanged\0"
    "row\0onMinimize\0onClose"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CalibrationBrowserView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   39,    2, 0x08 /* Private */,
       4,    1,   42,    2, 0x08 /* Private */,
       7,    1,   45,    2, 0x08 /* Private */,
       9,    0,   48,    2, 0x08 /* Private */,
      10,    0,   49,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CalibrationBrowserView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CalibrationBrowserView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onGraphTypeChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->onCalibrationItemChanged((*reinterpret_cast< QListWidgetItem*(*)>(_a[1]))); break;
        case 2: _t->onCalibrationCurrentChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->onMinimize(); break;
        case 4: _t->onClose(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CalibrationBrowserView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CalibrationBrowserView.data,
    qt_meta_data_CalibrationBrowserView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CalibrationBrowserView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CalibrationBrowserView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CalibrationBrowserView.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CalibrationBrowserView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
