#include <QBuffer>
#include <QDataStream>
#include "VariantStream.h"
static void run(quint8 isNull){
  QByteArray raw; { QDataStream d(&raw, QIODevice::WriteOnly); d << quint32(12) << isNull << quint32(128); raw.append(QByteArray(128,'x')); }
  QBuffer b; b.setData(raw); b.open(QIODevice::ReadOnly);
  VariantStream r(&b); auto c=r.read();
  qDebug() << qVersion() << "isNull" << isNull << c.typeName() << c.toByteArray().size();
}
int main(){ run(0); run(1);
  QBuffer b; b.open(QIODevice::ReadWrite); { VariantStream w(&b); w.write(QByteArray(128,'x')); } qDebug() << b.data().left(12).toHex(); }
