#include <QBuffer>
#include <QDataStream>
#include "VariantStream.h"
int main(){
  QBuffer b; b.open(QIODevice::ReadWrite);
  { VariantStream w(&b); w.write(QVariant(3)); w.write(QByteArray(128,'x')); w.write(QStringLiteral("abc")); }
  b.seek(0);
  VariantStream r(&b);
  auto a=r.read(); auto c=r.read(); auto d=r.read();
  qDebug() << qVersion() << a << c.toByteArray().size() << c.typeName() << d;
}
