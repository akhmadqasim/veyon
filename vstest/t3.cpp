#include <QBuffer>
#include <QDataStream>
#include <QVariant>
#include <QDebug>
static QByteArray mk(int ver, bool variant){ QByteArray raw; QDataStream d(&raw, QIODevice::WriteOnly); d.setVersion(ver);
  if(variant) d << QVariant(QByteArray(128,'x')); else d << QByteArray(128,'x'); return raw; }
int main(){
  for (int ver : {int(QDataStream::Qt_5_5), int(QDataStream::Qt_6_0), int(QDataStream::Qt_DefaultCompiledVersion)}) {
    { QByteArray raw=mk(ver,false); QDataStream d(raw); d.setVersion(ver); QByteArray o; d >> o; qDebug() << "A plain bytearray ver" << ver << "raw" << raw.size() << "out" << o.size() << d.status(); }
    { QByteArray raw=mk(ver,true); QDataStream d(raw); d.setVersion(ver); QVariant o; d >> o; qDebug() << "B variant ver" << ver << "raw" << raw.size() << "out" << o.toByteArray().size() << d.status(); }
    { QByteArray raw=mk(ver,true); QBuffer b(&raw); b.open(QIODevice::ReadOnly); QDataStream d(&b); d.setVersion(ver);
      d.startTransaction(); quint32 t; quint8 n; quint32 l; d >> t >> n >> l; d.rollbackTransaction();
      QVariant o; d >> o; qDebug() << "C variant after rollback ver" << ver << "out" << o.toByteArray().size() << d.status() << "pos" << b.pos(); }
    { QByteArray raw=mk(ver,true); QBuffer b(&raw); b.open(QIODevice::ReadOnly); QDataStream d(&b); d.setVersion(ver);
      QVariant o; d >> o; qDebug() << "D variant qbuffer ver" << ver << "out" << o.toByteArray().size() << d.status() << "pos" << b.pos(); }
    { QBuffer b; b.setData(mk(ver,true)); b.open(QIODevice::ReadOnly); QDataStream d(&b); d.setVersion(ver);
      QVariant o; d >> o; qDebug() << "E variant own-buffer ver" << ver << "out" << o.toByteArray().size() << d.status() << "pos" << b.pos(); }
  }
}
