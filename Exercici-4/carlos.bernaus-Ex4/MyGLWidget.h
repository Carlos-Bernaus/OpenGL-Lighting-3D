// MyGLWidget.h
#include "LL4GLWidget.h"
#include <QTimer>

class MyGLWidget : public LL4GLWidget {
  Q_OBJECT
  public:
    MyGLWidget(QWidget *parent=0) : LL4GLWidget(parent) {}
    ~MyGLWidget();

  public slots:
    void actualitzaAnimacio();

  protected:
    virtual void mouseMoveEvent(QMouseEvent *e);
    virtual void keyPressEvent(QKeyEvent* event); 
    virtual void paintGL();
    virtual void modelTransformPatricio();
    virtual void modelTransformFantasma(float posX, float posZ);
    virtual void modelTransformDiscoBall();
    virtual void initializeGL();

  private:
    int printOglError(const char file[], int line, const char func[]);

    float angleBola;
    float anglePersonatges;

    GLuint posFocusEscenaLoc;
    GLuint posFocusBola0Loc;
    GLuint posFocusBola1Loc;
    GLuint posFocusBola2Loc;
    GLuint posFocusBola3Loc;

    GLuint llumEscenaEncesaLoc;
    GLuint llumBola0EncesaLoc;
    GLuint llumBola1EncesaLoc;
    GLuint llumBola2EncesaLoc;
    GLuint llumBola3EncesaLoc;

    bool estatEscena; 
    bool estatBola0;
    bool estatBola1;
    bool estatBola2;
    bool estatBola3;

    int estatCicleB;

    void enviarFocus();
    void enviarEstatsLlums();

    QTimer *timerDisco;
};
