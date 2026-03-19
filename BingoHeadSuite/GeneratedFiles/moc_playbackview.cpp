/****************************************************************************
** Meta object code from reading C++ file 'playbackview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Sources/Widgets/playbackview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'playbackview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PlaybackView_t {
    QByteArrayData data[33];
    char stringdata0[414];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PlaybackView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PlaybackView_t qt_meta_stringdata_PlaybackView = {
    {
QT_MOC_LITERAL(0, 0, 12), // "PlaybackView"
QT_MOC_LITERAL(1, 13, 12), // "showSettings"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 10), // "onPlayStop"
QT_MOC_LITERAL(4, 38, 13), // "onPauseResume"
QT_MOC_LITERAL(5, 52, 6), // "onPrev"
QT_MOC_LITERAL(6, 59, 6), // "onNext"
QT_MOC_LITERAL(7, 66, 8), // "onBrowse"
QT_MOC_LITERAL(8, 75, 14), // "onOpenSettings"
QT_MOC_LITERAL(9, 90, 23), // "onPositionSliderPressed"
QT_MOC_LITERAL(10, 114, 24), // "onPositionSliderReleased"
QT_MOC_LITERAL(11, 139, 21), // "onPositionSliderMoved"
QT_MOC_LITERAL(12, 161, 5), // "value"
QT_MOC_LITERAL(13, 167, 18), // "onTimeLabelClicked"
QT_MOC_LITERAL(14, 186, 23), // "onPlaybackSourceChanged"
QT_MOC_LITERAL(15, 210, 20), // "onCalibrationChanged"
QT_MOC_LITERAL(16, 231, 25), // "onCalibrationUseItChanged"
QT_MOC_LITERAL(17, 257, 20), // "onDisplayModeChanged"
QT_MOC_LITERAL(18, 278, 5), // "index"
QT_MOC_LITERAL(19, 284, 6), // "onTick"
QT_MOC_LITERAL(20, 291, 5), // "posMs"
QT_MOC_LITERAL(21, 297, 7), // "totalMs"
QT_MOC_LITERAL(22, 305, 14), // "onStateChanged"
QT_MOC_LITERAL(23, 320, 7), // "playing"
QT_MOC_LITERAL(24, 328, 6), // "paused"
QT_MOC_LITERAL(25, 335, 5), // "isEOF"
QT_MOC_LITERAL(26, 341, 11), // "currentFile"
QT_MOC_LITERAL(27, 353, 7), // "onError"
QT_MOC_LITERAL(28, 361, 3), // "msg"
QT_MOC_LITERAL(29, 365, 14), // "onLevelsUpdate"
QT_MOC_LITERAL(30, 380, 4), // "left"
QT_MOC_LITERAL(31, 385, 5), // "right"
QT_MOC_LITERAL(32, 391, 22) // "onPortAudioStreamError"

    },
    "PlaybackView\0showSettings\0\0onPlayStop\0"
    "onPauseResume\0onPrev\0onNext\0onBrowse\0"
    "onOpenSettings\0onPositionSliderPressed\0"
    "onPositionSliderReleased\0onPositionSliderMoved\0"
    "value\0onTimeLabelClicked\0"
    "onPlaybackSourceChanged\0onCalibrationChanged\0"
    "onCalibrationUseItChanged\0"
    "onDisplayModeChanged\0index\0onTick\0"
    "posMs\0totalMs\0onStateChanged\0playing\0"
    "paused\0isEOF\0currentFile\0onError\0msg\0"
    "onLevelsUpdate\0left\0right\0"
    "onPortAudioStreamError"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PlaybackView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      20,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  114,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,  115,    2, 0x08 /* Private */,
       4,    0,  116,    2, 0x08 /* Private */,
       5,    0,  117,    2, 0x08 /* Private */,
       6,    0,  118,    2, 0x08 /* Private */,
       7,    0,  119,    2, 0x08 /* Private */,
       8,    0,  120,    2, 0x08 /* Private */,
       9,    0,  121,    2, 0x08 /* Private */,
      10,    0,  122,    2, 0x08 /* Private */,
      11,    1,  123,    2, 0x08 /* Private */,
      13,    0,  126,    2, 0x08 /* Private */,
      14,    0,  127,    2, 0x08 /* Private */,
      15,    1,  128,    2, 0x08 /* Private */,
      16,    0,  131,    2, 0x08 /* Private */,
      17,    1,  132,    2, 0x08 /* Private */,
      19,    2,  135,    2, 0x08 /* Private */,
      22,    4,  140,    2, 0x08 /* Private */,
      27,    1,  149,    2, 0x08 /* Private */,
      29,    2,  152,    2, 0x08 /* Private */,
      32,    1,  157,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   18,
    QMetaType::Void, QMetaType::LongLong, QMetaType::LongLong,   20,   21,
    QMetaType::Void, QMetaType::Bool, QMetaType::Bool, QMetaType::Bool, QMetaType::QString,   23,   24,   25,   26,
    QMetaType::Void, QMetaType::QString,   28,
    QMetaType::Void, QMetaType::Float, QMetaType::Float,   30,   31,
    QMetaType::Void, QMetaType::QString,   28,

       0        // eod
};

void PlaybackView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PlaybackView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showSettings(); break;
        case 1: _t->onPlayStop(); break;
        case 2: _t->onPauseResume(); break;
        case 3: _t->onPrev(); break;
        case 4: _t->onNext(); break;
        case 5: _t->onBrowse(); break;
        case 6: _t->onOpenSettings(); break;
        case 7: _t->onPositionSliderPressed(); break;
        case 8: _t->onPositionSliderReleased(); break;
        case 9: _t->onPositionSliderMoved((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 10: _t->onTimeLabelClicked(); break;
        case 11: _t->onPlaybackSourceChanged(); break;
        case 12: _t->onCalibrationChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 13: _t->onCalibrationUseItChanged(); break;
        case 14: _t->onDisplayModeChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 15: _t->onTick((*reinterpret_cast< qint64(*)>(_a[1])),(*reinterpret_cast< qint64(*)>(_a[2]))); break;
        case 16: _t->onStateChanged((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2])),(*reinterpret_cast< bool(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4]))); break;
        case 17: _t->onError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 18: _t->onLevelsUpdate((*reinterpret_cast< float(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 19: _t->onPortAudioStreamError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PlaybackView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlaybackView::showSettings)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject PlaybackView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_PlaybackView.data,
    qt_meta_data_PlaybackView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *PlaybackView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PlaybackView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PlaybackView.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int PlaybackView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 20)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 20;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 20)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 20;
    }
    return _id;
}

// SIGNAL 0
void PlaybackView::showSettings()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
