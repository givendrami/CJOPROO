#ifndef MOUSE_H
#define MOUSE_H

#include <QGraphicsItem>

// A classe Mouse herda publicamente da classe base QGraphicsItem do Qt.
// Isto significa que um "Mouse" e um item gráfico e herda todos os métodos e atributos necessários para ser desenhado no ecrã e interagir com o ambiente (GraphicsScene).
class Mouse : public QGraphicsItem
{
public:
    Mouse();

    // Os métodos boundingRect, shape e paint são virtuais na classe base (QGraphicsItem).
    // Aqui eles estão a ser reescritos para dar ao nosso rato uma forma e aparência específicas.
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

protected:
    // Sobrescreve o método advance para definir a lógica de movimento e física do rato a cada quadro da animação.
    void advance(int step) override;

private:
    // Estes atributos representam o estado interno do rato.
    // Sendo privados, só podem ser acedidos e modificados pela própria classe Mouse, garantindo a integridade dos dados.
    qreal angle = 0;
    qreal speed = 0;
    qreal mouseEyeDirection = 0;
    QColor color;
};

#endif