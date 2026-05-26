/****************************************************************************
** Meta object code from reading C++ file 'task3.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.18)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../task3.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'task3.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.18. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Task3_t {
    QByteArrayData data[21];
    char stringdata0[245];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Task3_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Task3_t qt_meta_stringdata_Task3 = {
    {
QT_MOC_LITERAL(0, 0, 5), // "Task3"
QT_MOC_LITERAL(1, 6, 9), // "onTestAll"
QT_MOC_LITERAL(2, 16, 0), // ""
QT_MOC_LITERAL(3, 17, 9), // "onTestAny"
QT_MOC_LITERAL(4, 27, 11), // "onTestCount"
QT_MOC_LITERAL(5, 39, 10), // "onTestFlip"
QT_MOC_LITERAL(6, 50, 13), // "onTestFlipPos"
QT_MOC_LITERAL(7, 64, 10), // "onTestNone"
QT_MOC_LITERAL(8, 75, 11), // "onTestReset"
QT_MOC_LITERAL(9, 87, 14), // "onTestResetPos"
QT_MOC_LITERAL(10, 102, 9), // "onTestSet"
QT_MOC_LITERAL(11, 112, 12), // "onTestSetPos"
QT_MOC_LITERAL(12, 125, 10), // "onTestSize"
QT_MOC_LITERAL(13, 136, 10), // "onTestTest"
QT_MOC_LITERAL(14, 147, 14), // "onTestToString"
QT_MOC_LITERAL(15, 162, 14), // "onTestToUllong"
QT_MOC_LITERAL(16, 177, 13), // "onTestToUlong"
QT_MOC_LITERAL(17, 191, 15), // "onTestOperators"
QT_MOC_LITERAL(18, 207, 12), // "onBitChanged"
QT_MOC_LITERAL(19, 220, 11), // "onClearBits"
QT_MOC_LITERAL(20, 232, 12) // "onSetAllBits"

    },
    "Task3\0onTestAll\0\0onTestAny\0onTestCount\0"
    "onTestFlip\0onTestFlipPos\0onTestNone\0"
    "onTestReset\0onTestResetPos\0onTestSet\0"
    "onTestSetPos\0onTestSize\0onTestTest\0"
    "onTestToString\0onTestToUllong\0"
    "onTestToUlong\0onTestOperators\0"
    "onBitChanged\0onClearBits\0onSetAllBits"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Task3[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      19,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,  109,    2, 0x08 /* Private */,
       3,    0,  110,    2, 0x08 /* Private */,
       4,    0,  111,    2, 0x08 /* Private */,
       5,    0,  112,    2, 0x08 /* Private */,
       6,    0,  113,    2, 0x08 /* Private */,
       7,    0,  114,    2, 0x08 /* Private */,
       8,    0,  115,    2, 0x08 /* Private */,
       9,    0,  116,    2, 0x08 /* Private */,
      10,    0,  117,    2, 0x08 /* Private */,
      11,    0,  118,    2, 0x08 /* Private */,
      12,    0,  119,    2, 0x08 /* Private */,
      13,    0,  120,    2, 0x08 /* Private */,
      14,    0,  121,    2, 0x08 /* Private */,
      15,    0,  122,    2, 0x08 /* Private */,
      16,    0,  123,    2, 0x08 /* Private */,
      17,    0,  124,    2, 0x08 /* Private */,
      18,    0,  125,    2, 0x08 /* Private */,
      19,    0,  126,    2, 0x08 /* Private */,
      20,    0,  127,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void Task3::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Task3 *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onTestAll(); break;
        case 1: _t->onTestAny(); break;
        case 2: _t->onTestCount(); break;
        case 3: _t->onTestFlip(); break;
        case 4: _t->onTestFlipPos(); break;
        case 5: _t->onTestNone(); break;
        case 6: _t->onTestReset(); break;
        case 7: _t->onTestResetPos(); break;
        case 8: _t->onTestSet(); break;
        case 9: _t->onTestSetPos(); break;
        case 10: _t->onTestSize(); break;
        case 11: _t->onTestTest(); break;
        case 12: _t->onTestToString(); break;
        case 13: _t->onTestToUllong(); break;
        case 14: _t->onTestToUlong(); break;
        case 15: _t->onTestOperators(); break;
        case 16: _t->onBitChanged(); break;
        case 17: _t->onClearBits(); break;
        case 18: _t->onSetAllBits(); break;
        default: ;
        }
    }
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject Task3::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_Task3.data,
    qt_meta_data_Task3,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Task3::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Task3::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Task3.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int Task3::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
QT_WARNING_POP
QT_END_MOC_NAMESPACE
