// MyGLWidget.cpp
#include "MyGLWidget.h"
#include <iostream>
#include <stdio.h>

#define printOpenGLError() printOglError(__FILE__, __LINE__)
#define CHECK() printOglError(__FILE__, __LINE__,__FUNCTION__)
#define DEBUG() std::cout << __FILE__ << " " << __LINE__ << " " << __FUNCTION__ << std::endl;

int MyGLWidget::printOglError(const char file[], int line, const char func[]) 
{
    GLenum glErr;
    int    retCode = 0;

    glErr = glGetError();
    const char * error = 0;
    switch (glErr)
    {
        case 0x0500:
            error = "GL_INVALID_ENUM";
            break;
        case 0x501:
            error = "GL_INVALID_VALUE";
            break;
        case 0x502: 
            error = "GL_INVALID_OPERATION";
            break;
        case 0x503:
            error = "GL_STACK_OVERFLOW";
            break;
        case 0x504:
            error = "GL_STACK_UNDERFLOW";
            break;
        case 0x505:
            error = "GL_OUT_OF_MEMORY";
            break;
        default:
            error = "unknown error!";
    }
    if (glErr != GL_NO_ERROR)
    {
        printf("glError in file %s @ line %d: %s function: %s\n",
                             file, line, error, func);
        retCode = 1;
    }
    return retCode;
}

MyGLWidget::~MyGLWidget() {
}

void MyGLWidget::mouseMoveEvent(QMouseEvent *e)
{
  makeCurrent();
  if (DoingInteractive == ROTATE)
  {
    angleY += (e->x() - xClick) * M_PI / ample;
    viewTransform ();
  }

  xClick = e->x();
  yClick = e->y();

  update ();
}

void MyGLWidget::keyPressEvent(QKeyEvent* event) {
  makeCurrent();
  switch (event->key()) {
  case Qt::Key_A: {
      // ...
      anglePersonatges += glm::radians(45.0f);
    break;
	}
  case Qt::Key_D: {
      // ...
      anglePersonatges -= glm::radians(45.0f);
    break;
	}
  case Qt::Key_E: {
      // ...
      estatEscena = !estatEscena;
    break;
	}
  case Qt::Key_B: {
      // ...
      estatCicleB = (estatCicleB + 1) % 8; // Avancem en el cicle circularment (0 a 7)
      
      if (estatCicleB == 1) estatBola0 = false;
      else if (estatCicleB == 2) estatBola1 = false;
      else if (estatCicleB == 3) estatBola2 = false;
      else if (estatCicleB == 4) estatBola3 = false;
      else if (estatCicleB == 5) estatBola0 = true;
      else if (estatCicleB == 6) estatBola1 = true;
      else if (estatCicleB == 7) estatBola2 = true;
      else if (estatCicleB == 0) estatBola3 = true;
    break;
	}	
  case Qt::Key_R: {
      // ...
      angleBola += glm::radians(5.0f);
    break;
	}
  case Qt::Key_S: {
      // ...
      if (timerDisco->isActive()) {
          timerDisco->stop();
      } else {
          timerDisco->start(100);
      }
    break;
	}	
  default: LL4GLWidget::keyPressEvent(event); break;
  }
  update();
}


void MyGLWidget::modelTransformPatricio ()
{
    glm::mat4 TG = glm::mat4(1.0f);
    TG = glm::translate(TG, glm::vec3(5.0f, 0.0f, 5.0f)); 
    TG = glm::rotate(TG, anglePersonatges, glm::vec3(0, 1, 0));    
    TG = glm::scale(TG, glm::vec3(escalaPatricio));  
    TG = glm::translate(TG, -centreBasePatricio);                  
  
    glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}
void MyGLWidget::modelTransformDiscoBall ()
{
    glm::mat4 TG = glm::mat4(1.0f);
    TG = glm::translate(TG, glm::vec3(5.0f, 5.0f, 5.0f)); 
    TG = glm::rotate(TG, angleBola, glm::vec3(0, 1, 0));           
    TG = glm::scale(TG, glm::vec3(escalaDiscoBall));
    TG = glm::translate(TG, -centreBaseDiscoBall);                 

    glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::modelTransformFantasma (float posX, float posZ)
{
  glm::mat4 TG = glm::mat4(1.0f);
  TG = glm::translate(TG, glm::vec3(posX, 0.5f, posZ));
  TG = glm::rotate(TG, anglePersonatges, glm::vec3(0, 1, 0));
  TG = glm::scale(TG, glm::vec3(escalaFantasma));
  TG = glm::translate(TG, -centreBaseFantasma);
  
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}



void MyGLWidget::paintGL ()
{
  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  program->bind();

  projectTransform();
  viewTransform();

  enviarFocus();
  enviarEstatsLlums();

  modelTransformTerra ();
  glBindVertexArray (VAO_Terra);
  glDrawArrays (GL_TRIANGLES, 0, 30);

  modelTransformPatricio ();
  glBindVertexArray (VAO_Patricio);
  glDrawArrays (GL_TRIANGLES, 0, patricio.faces().size()*3);

  modelTransformDiscoBall ();
  glBindVertexArray (VAO_DiscoBall);
  glDrawArrays (GL_TRIANGLES, 0, discoBall.faces().size()*3);

  glBindVertexArray (VAO_Fantasma);
  
  modelTransformFantasma (2.0f, 2.0f);
  glDrawArrays (GL_TRIANGLES, 0, fantasma.faces().size()*3);
  
  modelTransformFantasma (8.0f, 2.0f);
  glDrawArrays (GL_TRIANGLES, 0, fantasma.faces().size()*3);
  
  modelTransformFantasma (2.0f, 8.0f);
  glDrawArrays (GL_TRIANGLES, 0, fantasma.faces().size()*3);
  
  modelTransformFantasma (8.0f, 8.0f);
  glDrawArrays (GL_TRIANGLES, 0, fantasma.faces().size()*3);

  glBindVertexArray (0);
  program->release();
}


void MyGLWidget::initializeGL() {
  LL4GLWidget::initializeGL(); 
  
  angleBola = 0.0f;
  anglePersonatges = 0.0f;
  posFocusEscenaLoc = glGetUniformLocation (program->programId(), "posFocusEscenaSCO");
  posFocusBola0Loc  = glGetUniformLocation (program->programId(), "posFocusBola0SCO");
  posFocusBola1Loc  = glGetUniformLocation (program->programId(), "posFocusBola1SCO");
  posFocusBola2Loc  = glGetUniformLocation (program->programId(), "posFocusBola2SCO");
  posFocusBola3Loc  = glGetUniformLocation (program->programId(), "posFocusBola3SCO");

  llumEscenaEncesaLoc = glGetUniformLocation (program->programId(), "llumEscenaEncesa");
  llumBola0EncesaLoc  = glGetUniformLocation (program->programId(), "llumBola0Encesa");
  llumBola1EncesaLoc  = glGetUniformLocation (program->programId(), "llumBola1Encesa");
  llumBola2EncesaLoc  = glGetUniformLocation (program->programId(), "llumBola2Encesa");
  llumBola3EncesaLoc  = glGetUniformLocation (program->programId(), "llumBola3Encesa");

  estatEscena = true;
  estatBola0  = true;
  estatBola1  = true;
  estatBola2  = true;
  estatBola3  = true;

  estatCicleB = 0;

  timerDisco = new QTimer(this);
  connect(timerDisco, SIGNAL(timeout()), this, SLOT(actualitzaAnimacio()));

}

void MyGLWidget::enviarFocus()
{
  glm::vec3 posFocusEscenaSCA = glm::vec3(5.0f, 10.0f, 5.0f);
  glm::vec3 posFocusEscenaSCO = glm::vec3(View * glm::vec4(posFocusEscenaSCA, 1.0f));
  glUniform3fv(posFocusEscenaLoc, 1, &posFocusEscenaSCO[0]);

glm::mat4 TG_bola = glm::translate(glm::mat4(1.f), glm::vec3(5.0f, 5.0f, 5.0f)); 
  TG_bola = glm::rotate(TG_bola, angleBola, glm::vec3(0, 1, 0));           
  TG_bola = glm::scale(TG_bola, glm::vec3(escalaDiscoBall));    
  TG_bola = glm::translate(TG_bola, -centreBaseDiscoBall);

  glm::mat4 Matrix_Bola_to_SCO = View * TG_bola;

  glm::vec4 p0_scm = glm::vec4(1.2f, 0.0f, 0.0f, 1.0f);
  glm::vec4 p1_scm = glm::vec4(-1.2f, 0.0f, 0.0f, 1.0f);
  glm::vec4 p2_scm = glm::vec4(0.0f, 0.0f, 1.2f, 1.0f);
  glm::vec4 p3_scm = glm::vec4(0.0f, 0.0f, -1.2f, 1.0f);

  glm::vec3 p0_sco = glm::vec3(Matrix_Bola_to_SCO * p0_scm);
  glm::vec3 p1_sco = glm::vec3(Matrix_Bola_to_SCO * p1_scm);
  glm::vec3 p2_sco = glm::vec3(Matrix_Bola_to_SCO * p2_scm);
  glm::vec3 p3_sco = glm::vec3(Matrix_Bola_to_SCO * p3_scm);

  glUniform3fv(posFocusBola0Loc, 1, &p0_sco[0]);
  glUniform3fv(posFocusBola1Loc, 1, &p1_sco[0]);
  glUniform3fv(posFocusBola2Loc, 1, &p2_sco[0]);
  glUniform3fv(posFocusBola3Loc, 1, &p3_sco[0]);
}

void MyGLWidget::enviarEstatsLlums() {
  glUniform1i(llumEscenaEncesaLoc, estatEscena);
  glUniform1i(llumBola0EncesaLoc,  estatBola0);
  glUniform1i(llumBola1EncesaLoc,  estatBola1);
  glUniform1i(llumBola2EncesaLoc,  estatBola2);
  glUniform1i(llumBola3EncesaLoc,  estatBola3);
}


void MyGLWidget::actualitzaAnimacio()
{
  makeCurrent();

  angleBola += glm::radians(5.0f);
  estatCicleB = (estatCicleB + 1) % 8; 
  
  if (estatCicleB == 1) estatBola0 = false;
  else if (estatCicleB == 2) estatBola1 = false;
  else if (estatCicleB == 3) estatBola2 = false;
  else if (estatCicleB == 4) estatBola3 = false;
  else if (estatCicleB == 5) estatBola0 = true;
  else if (estatCicleB == 6) estatBola1 = true;
  else if (estatCicleB == 7) estatBola2 = true;
  else if (estatCicleB == 0) estatBola3 = true;

  enviarFocus();
  enviarEstatsLlums();

  update();

}