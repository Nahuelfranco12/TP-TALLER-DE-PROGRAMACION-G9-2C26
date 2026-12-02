#ifndef VISTA_RESPONSIVE_H_
#define VISTA_RESPONSIVE_H_

#include <QGraphicsView>
#include <QSize>

class VistaEscalada : public QGraphicsView {
  Q_OBJECT

public:
  VistaEscalada(QWidget *contenido, const QSize &tamanioDisenio,
                QWidget *parent = nullptr);

protected:
  void resizeEvent(QResizeEvent *evento) override;
};

#endif // VISTA_RESPONSIVE_H_
