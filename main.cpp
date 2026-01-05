#include <GL/glut.h>
#include <cmath>

float wave = 0.0f;
float gundamZ = -4.0f;

const float Z_MAX = 0.0f;
const float Z_MIN = -10.0f;

void drawGundamCloak() {
    glColor3f(0.7f, 0.0f, 0.0f);

    glBegin(GL_QUADS);
        glVertex3f(-0.4f, 1.2f, -0.3f);
        glVertex3f( 0.4f, 1.2f, -0.3f);
        glVertex3f( 0.6f, -1.4f + sin(wave)*0.2f, -0.5f);
        glVertex3f(-0.6f, -1.4f + sin(wave)*0.2f, -0.5f);
    glEnd();
}

void drawGundamBody() {
    glColor3f(1,1,1);
    glPushMatrix();
        glScalef(1.0f, 1.6f, 0.6f);
        glutSolidCube(1.0);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0,1.5,6, 0,0.5,0, 0,1,0);

    glPushMatrix();
        glTranslatef(0,0,gundamZ);
        drawGundamBody();
        drawGundamCloak();
    glPopMatrix();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int, int) {
    if ((key=='w'||key=='W') && gundamZ < Z_MAX) gundamZ += 0.2f;
    if ((key=='s'||key=='S') && gundamZ > Z_MIN) gundamZ -= 0.2f;
    if (key==27) exit(0);
}

void update(int) {
    wave += 0.05f;
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f,0.05f,0.1f,1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900,700);
    glutCreateWindow("Gundam Jubah");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}

