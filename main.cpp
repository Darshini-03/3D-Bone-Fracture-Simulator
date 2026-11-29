#include <windows.h>
#include <GL/freeglut.h>
#include <cstdlib>
#include <cstdio>

float rotationX = 20.0f;
float rotationY = 0.0f;
float zoom = 6.0f;

float fractureMove = 0.0f;
bool animationRunning = false;

bool mouseDragging = false;
int lastMouseX = 0;
int lastMouseY = 0;

GLUquadric* quad;

int windowWidth = 1000;
int windowHeight = 750;

// DRAW TEXT
void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18, text[i]
        );
    }
}

// DRAW RECTANGLE
void drawRectangle(float x, float y,
                   float width, float height,
                   float r, float g, float b)
{
    glColor3f(r, g, b);

    glBegin(GL_QUADS);

    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);

    glEnd();
}

// DRAW BUTTON
void drawButton(float x, float y,
                float width, float height,
                const char* label,
                float r, float g, float b)
{
    drawRectangle(
        x, y, width, height, r, g, b
    );

    glColor3f(1, 1, 1);

    drawText(x + 15, y + 27, label);
}

// UPPER BONE
void drawUpperBone()
{
    glColor3f(0.92f, 0.84f, 0.68f);

    glPushMatrix();

    glTranslatef(0, 0.15f, 0);
    glRotatef(-90, 1, 0, 0);

    gluCylinder(
        quad, 0.22, 0.30, 1.15, 32, 32
    );

    glPopMatrix();

    glPushMatrix();

    glTranslatef(0, 1.3f, 0);
    glScalef(1.4f, 0.8f, 1.2f);

    glutSolidSphere(0.45, 32, 32);

    glPopMatrix();

    glPushMatrix();

    glTranslatef(-0.55f, 1.55f, 0);

    glutSolidSphere(0.42, 32, 32);

    glPopMatrix();
}

// LOWER BONE
void drawLowerBone()
{
    glPushMatrix();

    glTranslatef(
        0.35f * fractureMove,
        -0.5f * fractureMove,
        0
    );

    glColor3f(0.92f, 0.84f, 0.68f);

    glPushMatrix();

    glTranslatef(0, -1.3f, 0);
    glRotatef(-90, 1, 0, 0);

    gluCylinder(
        quad, 0.30, 0.22, 1.15, 32, 32
    );

    glPopMatrix();

    glPushMatrix();

    glTranslatef(0, -1.3f, 0);
    glScalef(1.5f, 0.8f, 1.2f);

    glutSolidSphere(0.45, 32, 32);

    glPopMatrix();

    glPushMatrix();

    glTranslatef(0.28f, -1.45f, 0);

    glutSolidSphere(0.32, 32, 32);

    glPopMatrix();

    glPushMatrix();

    glTranslatef(-0.28f, -1.45f, 0);

    glutSolidSphere(0.32, 32, 32);

    glPopMatrix();

    glPopMatrix();
}

// FRACTURE LINE
void drawFracture()
{
    glDisable(GL_LIGHTING);

    glColor3f(0.9f, 0.05f, 0.02f);

    glLineWidth(4);

    glBegin(GL_LINE_STRIP);

    glVertex3f(-0.28f, 0, 0.28f);
    glVertex3f(-0.15f, -0.10f, 0.30f);
    glVertex3f(0, 0.05f, 0.30f);
    glVertex3f(0.12f, -0.08f, 0.30f);
    glVertex3f(0.28f, 0, 0.28f);

    glEnd();

    glLineWidth(1);

    glEnable(GL_LIGHTING);
}

// ANIMATION
void animate(int value)
{
    if (animationRunning && fractureMove < 1.0f)
    {
        fractureMove += 0.01f;

        if (fractureMove > 1.0f)
            fractureMove = 1.0f;

        glutPostRedisplay();
    }

    glutTimerFunc(16, animate, 0);
}

// DASHBOARD
void drawDashboard()
{
    char buffer[100];

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(
        0, windowWidth,
        windowHeight, 0
    );

    glMatrixMode(GL_MODELVIEW);

    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // DASHBOARD BACKGROUND
    drawRectangle(
        0, 0, windowWidth, 175,
        0.04f, 0.06f, 0.13f
    );

    // TITLE
    glColor3f(0.3f, 0.85f, 1.0f);

    drawText(
        25, 30,
        "3D BONE FRACTURE MOVEMENT SIMULATOR"
    );

    // BUTTONS
    drawButton(
        25, 55, 110, 45,
        "START", 0.0f, 0.55f, 0.20f
    );

    drawButton(
        155, 55, 110, 45,
        "PAUSE", 0.85f, 0.45f, 0.0f
    );

    drawButton(
        285, 55, 110, 45,
        "RESET", 0.75f, 0.10f, 0.10f
    );

    // FRACTURE STATUS
    glColor3f(1, 1, 1);

    if (fractureMove == 0.0f)
        drawText(430, 65, "Status: Ready");

    else if (fractureMove < 1.0f)
        drawText(430, 65, "Status: Displaced");

    else
        drawText(430, 65, "Status: Complete");

    // ANIMATION STATUS
    if (animationRunning)
        drawText(430, 95, "Animation: Running");

    else
        drawText(430, 95, "Animation: Paused");

    // DISPLACEMENT
    int percentage = (int)(fractureMove * 100);

    sprintf(
        buffer,
        "Displacement: %d%%",
        percentage
    );

    drawText(700, 65, buffer);

    // ROTATION
    sprintf(
        buffer,
        "X Rotation: %.1f",
        rotationX
    );

    drawText(700, 95, buffer);

    sprintf(
        buffer,
        "Y Rotation: %.1f",
        rotationY
    );

    drawText(700, 125, buffer);

    // INSTRUCTIONS
    glColor3f(0.7f, 0.8f, 0.9f);

    drawText(
        25, 145,
        "Drag: Rotate | Mouse Wheel: Zoom"
    );

    drawText(
        430, 145,
        "W A S D: Rotate | +/-: Zoom"
    );

    // RESTORE SETTINGS
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// DISPLAY
void display()
{
    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    gluLookAt(
        3.5, 2.5, zoom,
        0, 0, 0,
        0, 1, 0
    );

    glRotatef(rotationX, 1, 0, 0);
    glRotatef(rotationY, 0, 1, 0);

    drawUpperBone();
    drawLowerBone();
    drawFracture();

    drawDashboard();

    glutSwapBuffers();
}

// RESHAPE
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    windowWidth = w;
    windowHeight = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45.0,
        (float)w / h,
        1.0,
        100.0
    );

    glMatrixMode(GL_MODELVIEW);
}

// MOUSE CLICK
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            // Dashboard buttons
            if (y >= 55 && y <= 100)
            {
                if (x >= 25 && x <= 135)
                {
                    animationRunning = true;
                }

                else if (x >= 155 && x <= 265)
                {
                    animationRunning = false;
                }

                else if (x >= 285 && x <= 395)
                {
                    animationRunning = false;
                    fractureMove = 0.0f;
                }
            }

            // Start mouse dragging outside dashboard
            else if (y > 175)
            {
                mouseDragging = true;

                lastMouseX = x;
                lastMouseY = y;
            }
        }

        else
        {
            mouseDragging = false;
        }
    }

    // SCROLL UP
    if (button == 3 && state == GLUT_DOWN)
    {
        zoom -= 0.5f;

        if (zoom < 3.0f)
            zoom = 3.0f;
    }

    // SCROLL DOWN
    if (button == 4 && state == GLUT_DOWN)
    {
        zoom += 0.5f;

        if (zoom > 15.0f)
            zoom = 15.0f;
    }

    glutPostRedisplay();
}

// MOUSE ROTATION
void mouseMotion(int x, int y)
{
    if (mouseDragging)
    {
        rotationY += (x - lastMouseX) * 0.5f;

        rotationX += (y - lastMouseY) * 0.5f;

        lastMouseX = x;
        lastMouseY = y;

        glutPostRedisplay();
    }
}

// KEYBOARD
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '1':
            animationRunning = true;
            break;

        case '2':
            animationRunning = false;
            break;

        case '3':
            animationRunning = false;
            fractureMove = 0.0f;
            break;

        case 'a':
        case 'A':
            rotationY -= 5;
            break;

        case 'd':
        case 'D':
            rotationY += 5;
            break;

        case 'w':
        case 'W':
            rotationX -= 5;
            break;

        case 's':
        case 'S':
            rotationX += 5;
            break;

        case '+':
            zoom -= 0.5f;

            if (zoom < 3.0f)
                zoom = 3.0f;

            break;

        case '-':
            zoom += 0.5f;

            if (zoom > 15.0f)
                zoom = 15.0f;

            break;

        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

// MAIN FUNCTION
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(1000, 750);

    glutCreateWindow(
        "3D Bone Fracture Movement Simulator"
    );

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);

    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    GLfloat lightPosition[] = {
        2.0f, 5.0f, 5.0f, 1.0f
    };

    glLightfv(
        GL_LIGHT0,
        GL_POSITION,
        lightPosition
    );

    glClearColor(
        0.08f, 0.08f, 0.12f, 1.0f
    );

    quad = gluNewQuadric();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutMouseFunc(mouse);

    glutMotionFunc(mouseMotion);

    glutTimerFunc(16, animate, 0);

    glutMainLoop();

    return 0;
}
