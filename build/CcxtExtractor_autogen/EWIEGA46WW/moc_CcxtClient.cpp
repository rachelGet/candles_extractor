/****************************************************************************
** Meta object code from reading C++ file 'CcxtClient.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../CcxtClient.h"
#include <QtNetwork/QSslError>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CcxtClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CcxtClient_t {
    const uint offsetsAndSize[44];
    char stringdata0[239];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CcxtClient_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CcxtClient_t qt_meta_stringdata_CcxtClient = {
    {
QT_MOC_LITERAL(0, 10), // "CcxtClient"
QT_MOC_LITERAL(11, 20), // "candlestickDataReady"
QT_MOC_LITERAL(32, 0), // ""
QT_MOC_LITERAL(33, 4), // "time"
QT_MOC_LITERAL(38, 4), // "open"
QT_MOC_LITERAL(43, 4), // "high"
QT_MOC_LITERAL(48, 3), // "low"
QT_MOC_LITERAL(52, 5), // "close"
QT_MOC_LITERAL(58, 6), // "volume"
QT_MOC_LITERAL(65, 17), // "candlestickUpdate"
QT_MOC_LITERAL(83, 13), // "whaleDetected"
QT_MOC_LITERAL(97, 10), // "WhaleEvent"
QT_MOC_LITERAL(108, 5), // "event"
QT_MOC_LITERAL(114, 14), // "momentumUpdate"
QT_MOC_LITERAL(129, 16), // "MomentumSnapshot"
QT_MOC_LITERAL(146, 8), // "snapshot"
QT_MOC_LITERAL(155, 13), // "momentumReady"
QT_MOC_LITERAL(169, 13), // "onPollTimeout"
QT_MOC_LITERAL(183, 19), // "onTradesPollTimeout"
QT_MOC_LITERAL(203, 14), // "onNetworkReply"
QT_MOC_LITERAL(218, 14), // "QNetworkReply*"
QT_MOC_LITERAL(233, 5) // "reply"

    },
    "CcxtClient\0candlestickDataReady\0\0time\0"
    "open\0high\0low\0close\0volume\0candlestickUpdate\0"
    "whaleDetected\0WhaleEvent\0event\0"
    "momentumUpdate\0MomentumSnapshot\0"
    "snapshot\0momentumReady\0onPollTimeout\0"
    "onTradesPollTimeout\0onNetworkReply\0"
    "QNetworkReply*\0reply"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CcxtClient[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    6,   62,    2, 0x06,    1 /* Public */,
       9,    6,   75,    2, 0x06,    8 /* Public */,
      10,    1,   88,    2, 0x06,   15 /* Public */,
      13,    1,   91,    2, 0x06,   17 /* Public */,
      16,    1,   94,    2, 0x06,   19 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      17,    0,   97,    2, 0x08,   21 /* Private */,
      18,    0,   98,    2, 0x08,   22 /* Private */,
      19,    1,   99,    2, 0x08,   23 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Double, QMetaType::Double, QMetaType::Double, QMetaType::Double, QMetaType::Long,    3,    4,    5,    6,    7,    8,
    QMetaType::Void, QMetaType::QString, QMetaType::Double, QMetaType::Double, QMetaType::Double, QMetaType::Double, QMetaType::Long,    3,    4,    5,    6,    7,    8,
    QMetaType::Void, 0x80000000 | 11,   12,
    QMetaType::Void, 0x80000000 | 14,   15,
    QMetaType::Void, 0x80000000 | 14,   15,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 20,   21,

       0        // eod
};

void CcxtClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CcxtClient *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->candlestickDataReady((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<long>>(_a[6]))); break;
        case 1: _t->candlestickUpdate((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<long>>(_a[6]))); break;
        case 2: _t->whaleDetected((*reinterpret_cast< std::add_pointer_t<WhaleEvent>>(_a[1]))); break;
        case 3: _t->momentumUpdate((*reinterpret_cast< std::add_pointer_t<MomentumSnapshot>>(_a[1]))); break;
        case 4: _t->momentumReady((*reinterpret_cast< std::add_pointer_t<MomentumSnapshot>>(_a[1]))); break;
        case 5: _t->onPollTimeout(); break;
        case 6: _t->onTradesPollTimeout(); break;
        case 7: _t->onNetworkReply((*reinterpret_cast< std::add_pointer_t<QNetworkReply*>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< WhaleEvent >(); break;
            }
            break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MomentumSnapshot >(); break;
            }
            break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MomentumSnapshot >(); break;
            }
            break;
        case 7:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QNetworkReply* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CcxtClient::*)(QString , double , double , double , double , long );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CcxtClient::candlestickDataReady)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CcxtClient::*)(QString , double , double , double , double , long );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CcxtClient::candlestickUpdate)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CcxtClient::*)(WhaleEvent );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CcxtClient::whaleDetected)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CcxtClient::*)(MomentumSnapshot );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CcxtClient::momentumUpdate)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CcxtClient::*)(MomentumSnapshot );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CcxtClient::momentumReady)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject CcxtClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CcxtClient.offsetsAndSize,
    qt_meta_data_CcxtClient,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CcxtClient_t
, QtPrivate::TypeAndForceComplete<CcxtClient, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<long, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<double, std::false_type>, QtPrivate::TypeAndForceComplete<long, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<WhaleEvent, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<MomentumSnapshot, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<MomentumSnapshot, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QNetworkReply *, std::false_type>


>,
    nullptr
} };


const QMetaObject *CcxtClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CcxtClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CcxtClient.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CcxtClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void CcxtClient::candlestickDataReady(QString _t1, double _t2, double _t3, double _t4, double _t5, long _t6)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t5))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t6))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CcxtClient::candlestickUpdate(QString _t1, double _t2, double _t3, double _t4, double _t5, long _t6)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t5))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t6))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void CcxtClient::whaleDetected(WhaleEvent _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void CcxtClient::momentumUpdate(MomentumSnapshot _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void CcxtClient::momentumReady(MomentumSnapshot _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
