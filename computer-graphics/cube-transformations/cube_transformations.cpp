#include <GL/glut.h>
#include <GL/glui.h>
#include <cmath>


int MAIN_WIN;
int DRAW_LINE = 1, X0 = 0;
struct Point3D { float x, y, z, w; };
struct point3D { float a, b, c, d; };

typedef GLint vertex3 [3];
typedef GLint Vertex3 [3];

vertex3 pt [8] = { {0,0,0}, {0,1,0}, {1,0,0}, {1,1,0},
                   {0,0,1}, {0,1,1}, {1,0,1}, {1,1,1} };

Vertex3 Pt [8] = { {0,0,0}, {0,1,0}, {1,0,0}, {1,1,0},
                   {0,0,1}, {0,1,1}, {1,0,1}, {1,1,1} };



struct Matrix4x4 { float
    e11, e12, e13, e14,
    e21, e22, e23, e24,
    e31, e32, e33, e34,
    e41, e42, e43, e44;
};

struct matrix4x4 { float
    l11, l12, l13, l14,
    l21, l22, l23, l24,
    l31, l32, l33, l34,
    l41, l42, l43, l44;
};


Point3D C[8];
point3D D[8];
float ANGLE = 0, X = -200;

void quad(GLint n1,GLint n2,GLint n3,GLint n4)
{
	   glBegin(GL_QUADS);
	   glVertex3iv(pt [n1]);
	   glVertex3iv(pt [n2]);
	   glVertex3iv(pt [n3]);
	   glVertex3iv(pt [n4]);
	glEnd();
}

void quad2(GLint f1,GLint f2,GLint f3,GLint f4)
{
	   glBegin(GL_QUADS);
	   glVertex3iv(Pt [f1]);
	   glVertex3iv(Pt [f2]);
	   glVertex3iv(Pt [f3]);
	   glVertex3iv(Pt [f4]);
	glEnd();
}


void set_identity_matrix(Matrix4x4 &m)
{
    m.e11 = 1; m.e12 = 0; m.e13 = 0; m.e14 = 0;
    m.e21 = 0; m.e22 = 1; m.e23 = 0; m.e24 = 0;
    m.e31 = 0; m.e32 = 0; m.e33 = 1; m.e34 = 0;
    m.e41 = 0; m.e42 = 0; m.e43 = 0; m.e44 = 1;
}

void set_identity_matrix2(matrix4x4 &n)
{
    n.l11 = 1; n.l12 = 0; n.l13 = 0; n.l14 = 0;
    n.l21 = 0; n.l22 = 1; n.l23 = 0; n.l24 = 0;
    n.l31 = 0; n.l32 = 0; n.l33 = 1; n.l34 = 0;
    n.l41 = 0; n.l42 = 0; n.l43 = 0; n.l44 = 1;
}


void mul(Point3D &p, Matrix4x4 m)
{
    Point3D tmp;
    tmp.x = p.x * m.e11 + p.y * m.e12 + p.z * m.e13 + p.w * m.e14;
    tmp.y = p.x * m.e21 + p.y * m.e22 + p.z * m.e23 + p.w * m.e24;
    tmp.z = p.x * m.e31 + p.y * m.e32 + p.z * m.e33 + p.w * m.e34;
    tmp.w = p.x * m.e41 + p.y * m.e42 + p.z * m.e43 + p.w * m.e44;
    p = tmp;
}

void mul2(point3D &k, matrix4x4 n)
{
    point3D Tmp;
    Tmp.a = k.a * n.l11 + k.b * n.l12 + k.c * n.l13 + k.d * n.l14;
    Tmp.b = k.a * n.l21 + k.b * n.l22 + k.c * n.l23 + k.d * n.l24;
    Tmp.c = k.a * n.l31 + k.b * n.l32 + k.c * n.l33 + k.d * n.l34;
    Tmp.d = k.a * n.l41 + k.b * n.l42 + k.c * n.l43 + k.d * n.l44;
    k = Tmp;
}

void rotateA(point3D &k, float degrees)
{
    matrix4x4 n;
    set_identity_matrix2(n);
    float sinTheta = sin(degrees * M_PI / 180.0);
    float cosTheta = cos(degrees * M_PI / 180.0);
    n.l22 = cosTheta;
    n.l23 = -sinTheta;
    n.l32 = sinTheta;
    n.l33 = cosTheta;
    mul2(k, n);
}

void rotateB(point3D &k, float degrees)
{
    matrix4x4 n;
    set_identity_matrix2(n);
    float sinTheta = sin(degrees * M_PI / 180.0);
    float cosTheta = cos(degrees * M_PI / 180.0);
    n.l11 = cosTheta;
    n.l13 = sinTheta;
    n.l31 = -sinTheta;
    n.l33 = cosTheta;
    mul2(k, n);
}

void rotateC(point3D &k, float degrees)
{
    matrix4x4 n;
    set_identity_matrix2(n);
    float sinTheta = sin(degrees* M_PI / 180.0);
    float cosTheta = cos(degrees* M_PI / 180.0);
    n.l11 = cosTheta;
    n.l12 = -sinTheta;
    n.l21 = sinTheta;
    n.l22 = cosTheta;
    mul2(k, n);
}


void rotateX(Point3D &p, float degrees)
{
    Matrix4x4 m;
    set_identity_matrix(m);
    float sinTheta = sin(degrees * M_PI / 180.0);
    float cosTheta = cos(degrees * M_PI / 180.0);
    m.e22 = cosTheta;
    m.e23 = -sinTheta;
    m.e32 = sinTheta;
    m.e33 = cosTheta;
    mul(p, m);
}


void rotateY(Point3D &p, float degrees)
{
    Matrix4x4 m;
    set_identity_matrix(m);
    float sinTheta = sin(degrees * M_PI / 180.0);
    float cosTheta = cos(degrees * M_PI / 180.0);
    m.e11 = cosTheta;
    m.e13 = sinTheta;
    m.e31 = -sinTheta;
    m.e33 = cosTheta;
    mul(p, m);
}

void rotateZ(Point3D &p, float degrees)
{
    Matrix4x4 m;
    set_identity_matrix(m);
    float sinTheta = sin(degrees * M_PI / 180.0);
    float cosTheta = cos(degrees * M_PI / 180.0);
    m.e11 = cosTheta;
    m.e12 = -sinTheta;
    m.e21 = sinTheta;
    m.e22 = cosTheta;
    mul(p, m);
}

void scale(Point3D &p, float sx, float sy, float sz)
{
    Matrix4x4 m;
    set_identity_matrix(m);
    m.e11 = sx;
    m.e22 = sy;
    m.e33 = sz;
    mul(p, m);
}

void scale2(point3D &k, float sa, float sb, float sc)
{
    matrix4x4 n;
    set_identity_matrix2(n);
    n.l11 = sa;
    n.l22 = sb;
    n.l33 = sc;
    mul2(k, n);
}

void translate(Point3D &p, float tx, float ty, float tz)
{
    Matrix4x4 m;
    set_identity_matrix(m);
    m.e14 = tx;
    m.e24 = ty;
    m.e34 = tz;
    mul(p, m);
}


void draw_line(float x0, float y0, float x1, float y1)
{


    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glColor3f(1.0, 0.0, 1.0);
    glLineWidth(3.0);
    glBegin(GL_LINES);
    glVertex2f(x0, y0);
    glVertex2f(x1, y1);
    glEnd();
    glPopAttrib();

}

void draw_line2(float a0, float b0, float a1, float b1)
{

    glEnable(GL_LINE_STIPPLE);
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glColor3f(1.0, 1.0, 1.0);
    glLineStipple(1, 0x00FF);
    glBegin(GL_LINES);
    glVertex2f(a0, b0);
    glVertex2f(a1,b1);
    glEnd();
    glPopAttrib();

}

void draw_cube()
{
    for(int i = 0; i <= 3; i++)
    {
        draw_line(C[i % 4].x, C[i % 4].y, C[(i + 1) % 4].x, C[(i + 1) % 4].y);
        draw_line(C[i % 4 + 4].x, C[i % 4 + 4].y, C[(i + 1) % 4 + 4].x, C[(i + 1) % 4 + 4].y);
        draw_line(C[i].x, C[i].y, C[i + 4].x, C[i + 4].y);
    }
}

void draw_cube2()
{
    for(int i = 0; i <= 3; i++)
    {
        draw_line2(D[i % 4].a, D[i % 4].b, D[(i + 1) % 4].a, D[(i + 1) % 4].b);
        draw_line2(D[i % 4 + 4].a, D[i % 4 + 4].b, D[(i + 1) % 4 + 4].a, D[(i + 1) % 4 + 4].b);
        draw_line2(D[i].a, D[i].b, D[i + 4].a, D[i + 4].b);
    }
}



void create_cube()
{

    C[0].x = -0.5;  C[0].y = -0.5;  C[0].z = 0.5;  C[0].w = 1;
    C[1].x =  0.5;  C[1].y = -0.5;  C[1].z = 0.5;  C[1].w = 1;
    C[2].x =  0.5;  C[2].y =  0.5;  C[2].z = 0.5;  C[2].w = 1;
    C[3].x = -0.5;  C[3].y =  0.5;  C[3].z = 0.5;  C[3].w = 1;

    C[4].x = -0.5;  C[4].y = -0.5;  C[4].z = -0.5;  C[4].w = 1;
    C[5].x =  0.5;  C[5].y = -0.5;  C[5].z = -0.5;  C[5].w = 1;
    C[6].x =  0.5;  C[6].y =  0.5;  C[6].z = -0.5;  C[6].w = 1;
    C[7].x = -0.5;  C[7].y =  0.5;  C[7].z = -0.5;  C[7].w = 1;
}

void create_cube2()
{
    D[0].a = -0.5;  D[0].b = -0.5;  D[0].c = 0.5;  D[0].d = 1;
    D[1].a =  0.5;  D[1].b = -0.5;  D[1].c = 0.5;  D[1].d = 1;
    D[2].a =  0.5;  D[2].b =  0.5;  D[2].c = 0.5;  D[2].d = 1;
    D[3].a = -0.5;  D[3].b =  0.5;  D[3].c = 0.5;  D[3].d = 1;

    D[4].a = -0.5;  D[4].b = -0.5;  D[4].c = -0.5;  D[4].d = 1;
    D[5].a =  0.5;  D[5].b = -0.5;  D[5].c = -0.5;  D[5].d = 1;
    D[6].a =  0.5;  D[6].b =  0.5;  D[6].c = -0.5;  D[6].d = 1;
    D[7].a = -0.5;  D[7].b =  0.5;  D[7].c = -0.5;  D[7].d = 1;
}


void scale_cube(float sx, float sy, float sz)
{
       for(int i = 0; i <=7; i++)
        scale(C[i], 100, 100, 100);

}

void scale_cube2(float sa, float sb, float sc)
{
    for(int i = 0; i <=7; i++)
        scale2(D[i], 100, 100, 100);
}


void draw_axes()
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glEnable(GL_LINE_STIPPLE);
    glColor3f(1.0, 1.0, 1.0);
    glLineStipple(1, 0x00FF);
    glBegin(GL_LINES);
    glVertex2f(-240, 0);
    glVertex2f(240, 0);
    glVertex2f(0, -180);
    glVertex2f(0, 180);


    glEnd();
    glPopAttrib();



}


void reshape(int width, int height)
{
    int tx, ty, tw, th;
    GLUI_Master.get_viewport_area( &tx, &ty, &tw, &th );
    glViewport( tx, ty, tw, th );
}


void display()
{
	glClearColor(0, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

	draw_axes();
	create_cube();
	create_cube2();

	scale_cube2(100, 100, 100);


    for(int i = 0; i <=7; i++)
        {
            rotateA(D[i], 160);
            rotateB(D[i], 160);
            rotateC(D[i], 160);
        }


        draw_cube();
        draw_cube2();

        ANGLE += 1;
        X += 1;

       glFlush();
       glColor3ub(255, 0, 0);


       glutSwapBuffers();
}


void timer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0);
}

void buttonCallback(int id)
{
    switch (id) {
        case 0:
            display();
            scale_cube(100, 100, 100);
		 for(int i = 0; i <=7; i++)
	        translate(C[i], X, 0, 0);
	     for(int i = 0; i <=7; i++)
            {
                rotateX(C[i], ANGLE);
                rotateY(C[i], ANGLE);
                rotateZ(C[i], ANGLE);
            }
            break;
        case 1:
            display();
            for(int i = 0; i <=7; i++)
             {
              scale(C[i], X, 100, 100);
             }
             for(int i = 0; i <=7; i++)
              {
                rotateX(C[i], ANGLE);
                rotateY(C[i], ANGLE);
                rotateZ(C[i], ANGLE);
              }
            break;
        case 2:
            display();
            for(int i = 0; i <=7; i++)
              {
                scale(C[i], X, X, X);
              }

            for(int i = 0; i <=7; i++)
                translate(C[i], X, 0, 0);
            break;
        case 3:
            display();
            scale_cube(100, 100, 100);
                for(int i = 0; i <=7; i++)
                {

                    for(int ANGLE=0; ANGLE<=360; ANGLE++)
                    {
                       ANGLE = ANGLE * X;

                      rotateX(C[i], ANGLE);
                      rotateY(C[i], ANGLE);
                      rotateZ(C[i], ANGLE);
                   }
                }
            break;
        case 4:
            display();
             for(int i = 0; i <=7; i++)
                {
                  scale(C[i], X, X, X);
                }
             for(int i = 0; i <=7; i++)
                {
                    rotateX(C[i], ANGLE);
                    rotateY(C[i], ANGLE);
                    rotateZ(C[i], ANGLE);
                }
            break;
    }
}

void setup_glui()
{
    GLUI *glui = GLUI_Master.create_glui("Menu");


    GLUI_Panel *panel = glui->add_panel("Epiloges");


    //Create the buttons
    glui->add_button_to_panel(panel, "Metatopish kai peristrofh",0, buttonCallback );
    glui->add_button_to_panel(panel, "Klimakwsh kai peristrofh", 1, buttonCallback );
    glui->add_button_to_panel(panel, "Metatopish kai klimakwsh", 2, buttonCallback);
    glui->add_button_to_panel(panel, "2 peristrofes", 3, buttonCallback);
    glui->add_button_to_panel(panel, "Isotropikh klimakwsh kai peristrofh",4, buttonCallback);


    glui->set_main_gfx_window(glutGetWindow());
}



int main(int argc, char *argv[])
{

    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    MAIN_WIN = glutCreateWindow("OpenGL");
    glClearColor(1, 1, 1, 1);
    glutDisplayFunc(display);
    gluOrtho2D(-240, 240, -180, 180);

    setup_glui();

    glutMainLoop();


    return 0;

}

