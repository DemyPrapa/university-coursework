#include <GL/glut.h>
#include <GL/glui.h>

// Παράμετροι προοπτικής προβολής
float angle = 45.0f;
float aspect = 1.0f;
float nearVal = 1.0f;
float farVal = 100.0f;

// Παράμετροι μετασχηματισμού αντικειμένου
float translateX = 0.0f;
float translateY = 0.0f;
float translateZ = -5.0f;

float scaleX = 1.0f;
float scaleY = 1.0f;
float scaleZ = 1.0f;

float rotateX = 0.0f;
float rotateY = 0.0f;
float rotateZ = 0.0f;

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(angle, aspect, nearVal, farVal);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(translateX, translateY, translateZ);
    glScalef(scaleX, scaleY, scaleZ);
    glRotatef(rotateX, 1.0, 0.0, 0.0);
    glRotatef(rotateY, 0.0, 1.0, 0.0);
    glRotatef(rotateZ, 0.0, 0.0, 1.0);

    glBegin(GL_QUADS);
    // Εμπρός πλευρά
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(-1.0, -1.0, 1.0);
    glVertex3f(1.0, -1.0, 1.0);
    glVertex3f(1.0, 1.0, 1.0);
    glVertex3f(-1.0, 1.0, 1.0);
    // Πίσω πλευρά
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(-1.0, 1.0, -1.0);
    glVertex3f(1.0, 1.0, -1.0);
    glVertex3f(1.0, -1.0, -1.0);
    // Άνω πλευρά
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(-1.0, 1.0, -1.0);
    glVertex3f(-1.0, 1.0, 1.0);
    glVertex3f(1.0, 1.0, 1.0);
    glVertex3f(1.0, 1.0, -1.0);
    // Κάτω πλευρά
    glColor3f(1.0, 1.0, 0.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(1.0, -1.0, -1.0);
    glVertex3f(1.0, -1.0, 1.0);
    glVertex3f(-1.0, -1.0, 1.0);
    // Δεξιά πλευρά
    glColor3f(0.0, 1.0, 1.0);
    glVertex3f(1.0, -1.0, -1.0);
    glVertex3f(1.0, 1.0, -1.0);
    glVertex3f(1.0, 1.0, 1.0);
    glVertex3f(1.0, -1.0, 1.0);
    // Αριστερή πλευρά
    glColor3f(1.0, 0.0, 1.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(-1.0, -1.0, 1.0);
    glVertex3f(-1.0, 1.0, 1.0);
    glVertex3f(-1.0, 1.0, -1.0);
    glEnd();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    aspect = (float)w / (float)h;
    glutPostRedisplay();
}

void setupGlui() {
    GLUI *glui = GLUI_Master.create_glui("GLUI");

    GLUI_Spinner *spinnerAngle = new GLUI_Spinner(glui, "Angle", &angle);
    spinnerAngle->set_float_limits(1.0, 179.0);

    GLUI_Spinner *spinnerNear = new GLUI_Spinner(glui, "Near", &nearVal);
    spinnerNear->set_float_limits(0.1, 10.0);

    GLUI_Spinner *spinnerFar = new GLUI_Spinner(glui, "Far", &farVal);
    spinnerFar->set_float_limits(1.0, 1000.0);

    GLUI_Translation *transXY = new GLUI_Translation(glui, "Translate XY", GLUI_TRANSLATION_XY, &translateX);
    transXY->set_speed(0.1);

    GLUI_Translation *transZ = new GLUI_Translation(glui, "Translate Z", GLUI_TRANSLATION_Z, &translateZ);
    transZ->set_speed(0.1);

    GLUI_Spinner *spinnerScaleX = new GLUI_Spinner(glui, "Scale X", &scaleX);
    spinnerScaleX->set_float_limits(0.1, 10.0);

    GLUI_Spinner *spinnerScaleY = new GLUI_Spinner(glui, "Scale Y", &scaleY);
    spinnerScaleY->set_float_limits(0.1, 10.0);

    GLUI_Spinner *spinnerScaleZ = new GLUI_Spinner(glui, "Scale Z", &scaleZ);
    spinnerScaleZ->set_float_limits(0.1, 10.0);

    GLUI_Spinner *spinnerRotateX = new GLUI_Spinner(glui, "Rotate X", &rotateX);
    spinnerRotateX->set_float_limits(0.0, 360.0);

    GLUI_Spinner *spinnerRotateY = new GLUI_Spinner(glui, "Rotate Y", &rotateY);
    spinnerRotateY->set_float_limits(0.0, 360.0);

    GLUI_Spinner *spinnerRotateZ = new GLUI_Spinner(glui, "Rotate Z", &rotateZ);
    spinnerRotateZ->set_float_limits(0.0, 360.0);

    glui->set_main_gfx_window(glutGetWindow());
    GLUI_Master.set_glutIdleFunc(glutPostRedisplay);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Cube with GLUI");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glEnable(GL_DEPTH_TEST);

    setupGlui();

    glutMainLoop();
    return 0;
}
