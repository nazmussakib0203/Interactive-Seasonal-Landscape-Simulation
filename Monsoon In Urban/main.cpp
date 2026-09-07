#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>

using namespace std;

using namespace std;

// ======================================================
// SHARED GLOBAL VARIABLES (train + master animation switch)
// ======================================================

float trainX     = -55.0f;
float trainSpeed = 2.0f;

bool animationOn = true;   // S : master start / pause
bool trainMoving = true;   // T : train start / stop

float summerSmoke = 0.0f;  // smoke rise / fade phase (0..1) - used by drawTrain

// MONSOON-SCENE GLOBAL VARIABLES
// ======================================================

bool  monsoonLightStart   = false;
float monsoonCarMove      = 0.0f;
float monsoonBusMove      = 0.0f;
bool  monsoonCarStart     = false;
bool  monsoonBusStart     = false;
bool  monsoonDay          = true;
float monsoonCloudMove      = 0.0f;
float monsoonCloudDirection = 1.0f;
bool  monsoonCloudStart     = false;
bool  monsoonThunderStart   = false;
bool monsoonTreeMove = false;
float monsoonTreeAngle = 0.0f;
int monsoonTreeDirection = 1;
float monsoonRainfall = 0.0f;
bool monsoonRainfallStart = false;
int monsoonAdvertisement = 0;
int monsoonTrafficLight = 0;

// ======================================================
// CIRCLE HELPERS
// ======================================================

void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

void monsoonCircle(float cx, float cy, float radius,
                   float r, float g, float b)
{
    glColor3f(r, g, b);

    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416f / 180.0f;
        float x = cx + radius * cos(angle);
        float y = cy + radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

// ======================================================
// RAILWAY TRACK + TRAIN (shared helpers used by the Monsoon scene)
// ======================================================

void drawRailway()
{
    glColor3f(0.35f, 0.32f, 0.22f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  17.0f);
    glVertex2f(80.0f, 17.0f);
    glVertex2f(80.0f, 20.0f);
    glVertex2f(0.0f,  20.0f);
    glEnd();

    glColor3f(0.30f, 0.16f, 0.07f);
    for(float x = 0; x <= 80; x += 2.0f)
    {
        glBegin(GL_QUADS);
        glVertex2f(x,        17.3f);
        glVertex2f(x + 0.6f, 17.3f);
        glVertex2f(x + 0.6f, 19.7f);
        glVertex2f(x,        19.7f);
        glEnd();
    }

    glColor3f(0.10f, 0.10f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  17.9f);
    glVertex2f(80.0f, 17.9f);
    glVertex2f(80.0f, 18.2f);
    glVertex2f(0.0f,  18.2f);

    glVertex2f(0.0f,  19.1f);
    glVertex2f(80.0f, 19.1f);
    glVertex2f(80.0f, 19.4f);
    glVertex2f(0.0f,  19.4f);
    glEnd();
}


// ======================================================
// COMMON TRAIN SMOKE + TRAIN
// ======================================================

void summerSmokePuff(float bx, float by, float p)
{
    p = p - floor(p);
    float sx = bx - p * 3.0f;
    float sy = by + p * 6.0f;
    float r  = 1.0f + p * 1.4f;
    float a  = (1.0f - p) * 0.9f;

    glColor4f(0.90f, 0.90f, 0.90f, a);
    drawCircle(sx, sy, r);
}

void drawTrain(float x)
{
    float y = 19.4f;

    // COACH 3 (back) - blue
    float coach3 = x - 48.0f;
    glColor3f(0.05f, 0.28f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(coach3,          y);
    glVertex2f(coach3 + 14.0f,  y);
    glVertex2f(coach3 + 14.0f,  y + 4.8f);
    glVertex2f(coach3,          y + 4.8f);
    glEnd();

    // COACH 2 - green
    float coach2 = x - 32.0f;
    glColor3f(0.08f, 0.52f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(coach2,          y);
    glVertex2f(coach2 + 14.0f,  y);
    glVertex2f(coach2 + 14.0f,  y + 4.8f);
    glVertex2f(coach2,          y + 4.8f);
    glEnd();

    // COACH 1 - red
    float coach1 = x - 16.0f;
    glColor3f(0.75f, 0.12f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(coach1,          y);
    glVertex2f(coach1 + 14.0f,  y);
    glVertex2f(coach1 + 14.0f,  y + 4.8f);
    glVertex2f(coach1,          y + 4.8f);
    glEnd();

    // WINDOWS
    float coaches[3] = { coach3, coach2, coach1 };
    for(int c = 0; c < 3; c++)
    {
        glColor3f(0.98f, 0.82f, 0.10f);
        for(int w = 0; w < 4; w++)
        {
            glBegin(GL_QUADS);
            glVertex2f(coaches[c] + 1.2f + w * 3.0f, y + 2.0f);
            glVertex2f(coaches[c] + 3.0f + w * 3.0f, y + 2.0f);
            glVertex2f(coaches[c] + 3.0f + w * 3.0f, y + 3.7f);
            glVertex2f(coaches[c] + 1.2f + w * 3.0f, y + 3.7f);
            glEnd();
        }
    }

    // LOCOMOTIVE BODY
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(x,          y);
    glVertex2f(x + 15.0f,  y);
    glVertex2f(x + 15.0f,  y + 5.2f);
    glVertex2f(x,          y + 5.2f);
    glEnd();

    // FRONT NOSE
    glColor3f(0.75f, 0.06f, 0.03f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 15.0f, y);
    glVertex2f(x + 15.0f, y + 5.2f);
    glVertex2f(x + 18.0f, y);
    glEnd();

    // CABIN
    glColor3f(0.08f, 0.08f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(x + 6.0f,  y + 5.2f);
    glVertex2f(x + 13.0f, y + 5.2f);
    glVertex2f(x + 13.0f, y + 9.0f);
    glVertex2f(x + 6.0f,  y + 9.0f);
    glEnd();

    // CABIN WINDOW
    glColor3f(0.20f, 0.50f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(x + 8.0f,  y + 6.2f);
    glVertex2f(x + 11.0f, y + 6.2f);
    glVertex2f(x + 11.0f, y + 8.0f);
    glVertex2f(x + 8.0f,  y + 8.0f);
    glEnd();

    // CHIMNEY
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(x + 2.5f, y + 5.2f);
    glVertex2f(x + 4.0f, y + 5.2f);
    glVertex2f(x + 4.0f, y + 8.0f);
    glVertex2f(x + 2.5f, y + 8.0f);
    glEnd();

    // SMOKE (animated : rises upward and fades away)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    summerSmokePuff(x + 3.0f, y + 9.0f, summerSmoke + 0.00f);
    summerSmokePuff(x + 3.0f, y + 9.0f, summerSmoke + 0.25f);
    summerSmokePuff(x + 3.0f, y + 9.0f, summerSmoke + 0.50f);
    summerSmokePuff(x + 3.0f, y + 9.0f, summerSmoke + 0.75f);
    glDisable(GL_BLEND);

    // WHEELS
    glColor3f(0.02f, 0.02f, 0.02f);
    drawCircle(x + 3.0f,  y, 1.1f);
    drawCircle(x + 7.0f,  y, 1.1f);
    drawCircle(x + 11.0f, y, 1.1f);
    for(int c = 0; c < 3; c++)
    {
        drawCircle(coaches[c] + 3.0f,  y, 1.0f);
        drawCircle(coaches[c] + 11.0f, y, 1.0f);
    }
}

void monsoonWindows(float x1, float y1, float x2, float y2, float x3, float y3, float x4,
float y4, float a, float b)
{
    glColor3f(0.15f, 0.40f, 0.60f);
    if(monsoonLightStart == true)
    {
        glColor3f(1.0f, 0.90f, 0.30f);
    }
    glBegin(GL_POLYGON);
    glVertex2f(x1+a, y1+b);
    glVertex2f(x2+a, y2+b);
    glVertex2f(x3+a, y3+b);
    glVertex2f(x4+a, y4+b);
    glEnd();
}
void monsoonGround1()
{
    glColor3f(0.76f, 0.68f, 0.52f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 17.0f);
    glVertex2f(80.0f, 17.0f);
    glVertex2f(80.0, 20.0f);
    glVertex2f(0.0, 20.0f);
    glEnd();
}

void monsoonHouse()
{
    glColor3f(0.65f, 0.65f, 0.65f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 23.0f);
    glVertex2f(10.0f, 23.0f);
    glVertex2f(10.0, 38.0f);
    glVertex2f(0.0, 38.0f);
    glEnd();

    glColor3f(0.45f, 0.22f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(3.0f, 23.0f);
    glVertex2f(7.0f, 23.0f);
    glVertex2f(7.0, 29.0f);
    glVertex2f(3.0, 29.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(5.0f, 29.0f);
    glVertex2f(5.0f, 23.0f);
    glEnd();

    monsoonWindows(1.0f,30.5f,4.0f,30.5f,4.0f,33.0f,1.0f,33.0f,0.0f,0.0f);
    monsoonWindows(1.0f,30.5f,4.0f,30.5f,4.0f,33.0f,1.0f,33.0f,0.0f,4.0f);
    monsoonWindows(1.0f,30.5f,4.0f,30.5f,4.0f,33.0f,1.0f,33.0f,5.0f,0.0f);
    monsoonWindows(1.0f,30.5f,4.0f,30.5f,4.0f,33.0f,1.0f,33.0f,5.0f,4.0f);
}

void monsoonHouse1()
{
    glColor3f(0.65f, 0.65f, 0.65f); glBegin(GL_POLYGON);
    glVertex2f(25.0f, 23.0f);
    glVertex2f(35.0f, 23.0f);
    glVertex2f(35.0, 38.0f);
    glVertex2f(25.0, 38.0f);
    glEnd();

    glColor3f(0.45f, 0.22f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(28.0f, 23.0f);
    glVertex2f(32.0f, 23.0f);
    glVertex2f(32.0, 29.0f);
    glVertex2f(28.0, 29.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(30.0f, 29.0f);
    glVertex2f(30.0f, 23.0f);
    glEnd();

    monsoonWindows(26.0f,30.5f,29.0f,30.5f,29.0f,33.0f,26.0f,33.0f,0.0f,0.0f);
    monsoonWindows(26.0f,30.5f,29.0f,30.5f,29.0f,33.0f,26.0f,33.0f,0.0f,4.0f);
    monsoonWindows(26.0f,30.5f,29.0f,30.5f,29.0f,33.0f,26.0f,33.0f,5.0f,0.0f);
    monsoonWindows(26.0f,30.5f,29.0f,30.5f,29.0f,33.0f,26.0f,33.0f,5.0f,4.0f);
}

void monsoonHouse2()
{
    glColor3f(0.65f, 0.65f, 0.65f); glBegin(GL_POLYGON);
    glVertex2f(50.0f, 23.0f);
    glVertex2f(60.0f, 23.0f);
    glVertex2f(60.0, 38.0f);
    glVertex2f(50.0, 38.0f);
    glEnd();

    glColor3f(0.45f, 0.22f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(53.0f, 23.0f);
    glVertex2f(57.0f, 23.0f);
    glVertex2f(57.0, 29.0f);
    glVertex2f(53.0, 29.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(55.0f, 29.0f);
    glVertex2f(55.0f, 23.0f);
    glEnd();

    monsoonWindows(51.0f,30.5f,54.0f,30.5f,54.0f,33.0f,51.0f,33.0f,0.0f,0.0f);
    monsoonWindows(51.0f,30.5f,54.0f,30.5f,54.0f,33.0f,51.0f,33.0f,0.0f,4.0f);
    monsoonWindows(51.0f,30.5f,54.0f,30.5f,54.0f,33.0f,51.0f,33.0f,5.0f,0.0f);
    monsoonWindows(51.0f,30.5f,54.0f,30.5f,54.0f,33.0f,51.0f,33.0f,5.0f,4.0f);
}

void monsoonHouse3()
{
    glColor3f(0.65f, 0.65f, 0.65f); glBegin(GL_POLYGON);
    glVertex2f(70.0f, 23.0f);
    glVertex2f(80.0f, 23.0f);
    glVertex2f(80.0, 38.0f);
    glVertex2f(70.0, 38.0f);
    glEnd();

    glColor3f(0.45f, 0.22f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(73.0f, 23.0f);
    glVertex2f(77.0f, 23.0f);
    glVertex2f(77.0, 29.0f);
    glVertex2f(73.0, 29.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(75.0f, 29.0f);
    glVertex2f(75.0f, 23.0f);
    glEnd();

    monsoonWindows(71.0f,30.5f,74.0f,30.5f,74.0f,33.0f,71.0f,33.0f,0.0f,0.0f);
    monsoonWindows(71.0f,30.5f,74.0f,30.5f,74.0f,33.0f,71.0f,33.0f,0.0f,4.0f);
    monsoonWindows(71.0f,30.5f,74.0f,30.5f,74.0f,33.0f,71.0f,33.0f,5.0f,0.0f);
    monsoonWindows(71.0f,30.5f,74.0f,30.5f,74.0f,33.0f,71.0f,33.0f,5.0f,4.0f);
}

void monsoonHouse4()
{
    glColor3f(0.65f, 0.65f, 0.65f); glBegin(GL_POLYGON);
    glVertex2f(11.0f, 23.0f);
    glVertex2f(18.0f, 23.0f);
    glVertex2f(18.0, 35.0f);
    glVertex2f(11.0, 35.0f);
    glEnd();

    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,0.0f,0.0f);
    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,0.0f,4.0f);
    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,0.0f,8.0f);
    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,3.0f,0.0f);
    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,3.0f,4.0f);
    monsoonWindows(12.0f,24.0f,14.0f,24.0f,14.0f,26.0f,12.0f,26.0f,3.0f,8.0f);
}

void monsoonCar()
{
    glColor3f(0.95f, 0.75f, 0.05f);

    glPushMatrix();
    glTranslatef(monsoonCarMove,0.0f,0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(15.0f, 5.0f);
    glVertex2f(22.0f, 5.0f);
    glVertex2f(22.0, 7.0f);
    glVertex2f(15.0, 7.0f);
    glEnd();

    glColor3f(0.65f, 0.85f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(18.0f, 7.0f);
    glVertex2f(21.0f, 7.0f);
    glVertex2f(21.0, 9.0f);
    glVertex2f(18.0, 9.0f);
    glEnd();

    monsoonCircle(16.5f, 4.4f, 0.8f, 0.0f, 0.0f, 0.0f);
monsoonCircle(20.5f, 4.4f, 0.8f, 0.0f, 0.0f, 0.0f);
    glPopMatrix();
}

void monsoonCarUpdate(int value)
{
    if(monsoonCarStart == true)
    {
        monsoonCarMove -= 0.5f;
        if(monsoonCarMove <= -22.0f)
        {
            monsoonCarMove = 80.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20,monsoonCarUpdate,0);
}

void monsoonBus()
{
    glColor3f(0.95f, 0.4f, 0.05f);

    glPushMatrix();
    glTranslatef(monsoonBusMove,0.0f,0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(45.0f, 7.0f);
    glVertex2f(56.5f, 7.0f);
    glVertex2f(56.5f, 13.0f);
    glVertex2f(45.0f, 13.0f);
    glEnd();

    glColor3f(0.65f, 0.85f, 1.0f);

    glBegin(GL_POLYGON);
    glVertex2f(45.0f, 9.0f);
    glVertex2f(47.0f, 9.0f);
    glVertex2f(47.0f, 12.4f);
    glVertex2f(45.0f, 12.4f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(48.0f, 10.0f);
    glVertex2f(50.0f, 10.0f);
    glVertex2f(50.0f, 12.0f);
    glVertex2f(48.0f, 12.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(51.0f, 10.0f);
    glVertex2f(53.0f, 10.0f);
    glVertex2f(53.0f, 12.0f);
    glVertex2f(51.0f, 12.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(54.0f, 10.0f);
    glVertex2f(56.0f, 10.0f);
    glVertex2f(56.0f, 12.0f);
    glVertex2f(54.0f, 12.0f);
    glEnd();

    monsoonCircle(47.0f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f);
monsoonCircle(54.0f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    glPopMatrix();
}

void monsoonBusUpdate(int value)
{
    if(monsoonBusStart == true)
    {
        monsoonBusMove -= 0.5f;
        if(monsoonBusMove <= -55.0f)
        {
            monsoonBusMove = 60.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20,monsoonBusUpdate,0);
}

void monsoonTree1()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(46.4f, 23.0f);
    glVertex2f(47.0f, 23.0f);
    glVertex2f(47.0f, 27.0f);
    glVertex2f(46.4f, 27.0f);
    glEnd();

    glColor3f(0.45f, 0.85f, 0.4f);
    glPushMatrix();
    glTranslatef(46.4f, 23.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-46.4f,-23.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(45.4f, 26.0f);
    glVertex2f(48.0f, 26.0f);
    glVertex2f(46.8, 29.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(45.4f, 27.0f);
    glVertex2f(48.0f, 27.0f);
    glVertex2f(46.7, 29.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree2()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(3.2f, 10.0f);
    glVertex2f(3.8f, 10.0f);
    glVertex2f(3.8f, 12.0f);
    glVertex2f(3.2f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(3.2f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-3.2f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(2.0f, 12.0f);
    glVertex2f(5.0f, 12.0f);
    glVertex2f(3.5, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(2.0f, 13.0f);
    glVertex2f(5.0f, 13.0f);
    glVertex2f(3.5, 14.5f);
    glEnd();
    glPopMatrix();
}

void monsoonTree3()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(9.2f, 10.0f);
    glVertex2f(9.8f, 10.0f);
    glVertex2f(9.8f, 12.0f);
    glVertex2f(9.2f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(9.2f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-9.2f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(8.0f, 12.0f);
    glVertex2f(11.0f, 12.0f);
    glVertex2f(9.5, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(8.0f, 13.0f);
    glVertex2f(11.0f, 13.0f);
    glVertex2f(9.5, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree4()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(69.0f, 10.0f);
    glVertex2f(69.6f, 10.0f);
    glVertex2f(69.6f, 12.0f);
    glVertex2f(69.0f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(69.0f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-69.0f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(67.8f, 12.0f);
    glVertex2f(70.8f, 12.0f);
    glVertex2f(69.3, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(67.8f, 13.0f);
    glVertex2f(70.8f, 13.0f);
    glVertex2f(69.3, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree5()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(74.0f, 10.0f);
    glVertex2f(74.6f, 10.0f);
    glVertex2f(74.6f, 12.0f);
    glVertex2f(74.0f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(74.0f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-74.0f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(72.8f, 12.0f);
    glVertex2f(75.8f, 12.0f);
    glVertex2f(74.3, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(72.8f, 13.0f);
    glVertex2f(75.8f, 13.0f);
    glVertex2f(74.3, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree6()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(38.2f, 10.0f);
    glVertex2f(38.8f, 10.0f);
    glVertex2f(38.8f, 12.0f);
    glVertex2f(38.2f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(38.2f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-38.2f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(37.0f, 12.0f);
    glVertex2f(40.0f, 12.0f);
    glVertex2f(38.5, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(37.0f, 13.0f);
    glVertex2f(40.0f, 13.0f);
    glVertex2f(38.5, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree7()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(33.2f, 10.0f);
    glVertex2f(33.8f, 10.0f);
    glVertex2f(33.8f, 12.0f);
    glVertex2f(33.2f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(33.2f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-33.2f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(32.0f, 12.0f);
    glVertex2f(35.0f, 12.0f);
    glVertex2f(33.5, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(32.0f, 13.0f);
    glVertex2f(35.0f, 13.0f);
    glVertex2f(33.5, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree8()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(48.2f, 10.0f);
    glVertex2f(48.8f, 10.0f);
    glVertex2f(48.8f, 12.0f);
    glVertex2f(48.2f, 12.0f);
    glEnd();

    glColor3f(0.30f, 0.65f, 0.25f);
    glPushMatrix();
    glTranslatef(48.2f, 10.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-48.2f, -10.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(47.0f, 12.0f);
    glVertex2f(50.0f, 12.0f);
    glVertex2f(48.5, 13.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(47.0f, 13.0f);
    glVertex2f(50.0f, 13.0f);
    glVertex2f(48.5, 14.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree9()
{
    glColor3f(0.75f, 0.50f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(22.4f, 23.0f);
    glVertex2f(23.0f, 23.0f);
    glVertex2f(23.0f, 27.0f);
    glVertex2f(22.4f, 27.0f);
    glEnd();
    glColor3f(0.45f, 0.85f, 0.4f);
    glPushMatrix();
    glTranslatef(22.4f, 23.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-22.4f, -23.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(21.4f, 26.0f);
    glVertex2f(24.0f, 26.0f);
    glVertex2f(22.8, 29.0f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(21.4f, 27.0f);
    glVertex2f(24.0f, 27.0f);
    glVertex2f(22.7, 29.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTree10()
{
    glColor3f(0.75f, 0.50f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2f(64.9f, 23.0f);
    glVertex2f(65.5f, 23.0f);
    glVertex2f(65.5f, 27.0f);
    glVertex2f(64.9f, 27.0f);
    glEnd();
    glColor3f(0.45f, 0.85f, 0.4f);
    glPushMatrix();
    glTranslatef(64.9f, 23.0f, 0.0f);
    glRotatef(monsoonTreeAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-64.9f, -23.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(63.9f, 26.0f);
    glVertex2f(66.5f, 26.0f);
    glVertex2f(65.3, 29.0f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(63.9f, 27.0f);
    glVertex2f(66.5f, 27.0f);
    glVertex2f(65.2, 29.5f);
    glEnd();

    glPopMatrix();
}

void monsoonTreeUpdate(int value)
{
    if(monsoonTreeMove)
    {
        monsoonTreeAngle += 0.2f * monsoonTreeDirection;

        if(monsoonTreeAngle > 3.0f)
            monsoonTreeDirection = -1;

        if(monsoonTreeAngle < -3.0f)
            monsoonTreeDirection = 1;
    }

    glutPostRedisplay();
    glutTimerFunc(20, monsoonTreeUpdate, 0);
}

void monsoonRoad()
{
    glColor3f(0.45f, 0.45f, 0.45f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 3.0f);
    glVertex2f(80.0f, 3.0f);
    glVertex2f(80.0, 10.0f);
    glVertex2f(0.0, 10.0f);
    glEnd();
}

void monsoonRoadCrossing()
{
    // Dark base
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(15.0f, 3.0f);
    glVertex2f(21.0f, 3.0f);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(19.0f, 10.0f);
    glEnd();

    // White zebra stripes
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_POLYGON);
    glVertex2f(15.6f, 3.8f);
    glVertex2f(16.8f, 3.8f);
    glVertex2f(20.8f, 4.6f);
    glVertex2f(19.6f, 4.6f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(16.5f, 5.0f);
    glVertex2f(17.7f, 5.0f);
    glVertex2f(21.7f, 5.8f);
    glVertex2f(20.5f, 5.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(17.4f, 6.2f);
    glVertex2f(18.6f, 6.2f);
    glVertex2f(22.6f, 7.0f);
    glVertex2f(21.4f, 7.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(18.3f, 7.4f);
    glVertex2f(19.5f, 7.4f);
    glVertex2f(23.5f, 8.2f);
    glVertex2f(22.3f, 8.2f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(19.2f, 8.6f);
    glVertex2f(20.4f, 8.6f);
    glVertex2f(24.4f, 9.4f);
    glVertex2f(23.2f, 9.4f);
    glEnd();
}
void monsoonLight1()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(19.0f, 23.0f);
    glVertex2f(19.4f, 23.0f);
    glVertex2f(19.4f, 28.0f);
    glVertex2f(19.0, 28.0f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(18.5f, 28.0f);
    glVertex2f(19.9f, 28.0f);
    glVertex2f(19.9f, 30.0f);
    glVertex2f(18.5f, 30.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(18.8f, 28.0f);
    glVertex2f(19.6f, 28.0f);
    glVertex2f(19.6f, 30.0f);
    glVertex2f(18.8f, 30.0f);
    glVertex2f(18.8f, 28.0f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(19.0f, 30.0f);
    glVertex2f(19.4f, 30.0f);
    glVertex2f(19.4f, 30.2f);
    glVertex2f(19.0f, 30.2f);
    glEnd();
}

void monsoonLight2()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(61.0f, 23.0f);
    glVertex2f(61.4f, 23.0f);
    glVertex2f(61.4f, 28.0f);
    glVertex2f(61.0, 28.0f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(60.5f, 28.0f);
    glVertex2f(61.9f, 28.0f);
    glVertex2f(61.9f, 30.0f);
    glVertex2f(60.5f, 30.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(60.8f, 28.0f);
    glVertex2f(61.6f, 28.0f);
    glVertex2f(61.6f, 30.0f);
    glVertex2f(60.8f, 30.0f);
    glVertex2f(60.8f, 28.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(61.0f, 30.0f);
    glVertex2f(61.4f, 30.0f);
    glVertex2f(61.4f, 30.2f);
    glVertex2f(61.0f, 30.2f);
    glEnd();
}

void monsoonLight3()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(68.6f, 23.0f);
    glVertex2f(69.0f, 23.0f);
    glVertex2f(69.0f, 28.0f);
    glVertex2f(68.6, 28.0f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(68.1f, 28.0f);
    glVertex2f(69.5f, 28.0f);
    glVertex2f(69.5f, 30.0f);
    glVertex2f(68.1f, 30.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(68.4f, 28.0f);
    glVertex2f(69.2f, 28.0f);
    glVertex2f(69.2f, 30.0f);
    glVertex2f(68.4f, 30.0f);
    glVertex2f(68.4f, 28.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(68.6f, 30.0f);
    glVertex2f(69.0f, 30.0f);
    glVertex2f(69.0f, 30.2f);
    glVertex2f(68.6f, 30.2f);
    glEnd();
}

void monsoonStreetLamp1()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(16.0f, 10.0f);
    glVertex2f(16.4f, 10.0f);
    glVertex2f(16.4f, 16.8f);
    glVertex2f(16.0, 16.8f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(16.0f, 16.3f);
    glVertex2f(16.0f, 16.8f);
    glVertex2f(13.6f, 15.5f);
    glVertex2f(13.9, 15.3f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(13.6f, 15.5f);
    glVertex2f(13.9f, 15.3f);
    glVertex2f(13.9f, 14.75f);
    glVertex2f(13.6f, 15.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(13.9f, 15.3f);
    glVertex2f(13.9f, 14.75f);
    glVertex2f(14.74f, 15.15f);
    glVertex2f(14.74f, 15.70f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(13.6f, 15.5f);
    glVertex2f(13.9f, 15.3f);
    glVertex2f(13.9f, 14.75f);
    glVertex2f(13.6f, 15.0f);
    glVertex2f(13.6f, 15.5f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(13.9f, 15.3f);
    glVertex2f(13.9f, 14.75f);
    glVertex2f(14.74f, 15.15f);
    glVertex2f(14.74f, 15.70f);
    glVertex2f(13.9f, 15.3f);
    glEnd();
}

void monsoonStreetLamp2()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(43.0f, 10.0f);
    glVertex2f(43.4f, 10.0f);
    glVertex2f(43.4f, 16.8f);
    glVertex2f(43.0, 16.8f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(43.0f, 16.3f);
    glVertex2f(43.0f, 16.8f);
    glVertex2f(40.6f, 15.5f);
    glVertex2f(40.9, 15.3f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(40.6f, 15.5f);
    glVertex2f(40.9f, 15.3f);
    glVertex2f(40.9f, 14.75f);
    glVertex2f(40.6f, 15.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(40.9f, 15.3f);
    glVertex2f(40.9f, 14.75f);
    glVertex2f(41.74f, 15.15f);
    glVertex2f(41.74f, 15.70f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(40.6f, 15.5f);
    glVertex2f(40.9f, 15.3f);
    glVertex2f(40.9f, 14.75f);
    glVertex2f(40.6f, 15.0f);
    glVertex2f(40.6f, 15.5f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(40.9f, 15.3f);
    glVertex2f(40.9f, 14.75f);
    glVertex2f(41.74f, 15.15f);
    glVertex2f(41.74f, 15.70f);
    glVertex2f(40.9f, 15.3f);
    glEnd();
}

void monsoonStreetLamp3()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(66.0f, 10.0f);
    glVertex2f(66.4f, 10.0f);
    glVertex2f(66.4f, 16.8f);
    glVertex2f(66.0, 16.8f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(66.0f, 16.3f);
    glVertex2f(66.0f, 16.8f);
    glVertex2f(63.6f, 15.5f);
    glVertex2f(63.9, 15.3f);
    glEnd();

    if(monsoonLightStart == true) glColor3f(1.0f, 0.90f, 0.30f);
    else glColor3f(0.50f, 0.50f, 0.50f);

    glBegin(GL_POLYGON);
    glVertex2f(63.6f, 15.5f);
    glVertex2f(63.9f, 15.3f);
    glVertex2f(63.9f, 14.75f);
    glVertex2f(63.6f, 15.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(63.9f, 15.3f);
    glVertex2f(63.9f, 14.75f);
    glVertex2f(64.74f, 15.15f);
    glVertex2f(64.74f, 15.70f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(63.6f, 15.5f);
    glVertex2f(63.9f, 15.3f);
    glVertex2f(63.9f, 14.75f);
    glVertex2f(63.6f, 15.0f);
    glVertex2f(63.6f, 15.5f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(63.9f, 15.3f);
    glVertex2f(63.9f, 14.75f);
    glVertex2f(64.74f, 15.15f);
    glVertex2f(64.74f, 15.70f);
    glVertex2f(63.9f, 15.3f);
    glEnd();
}

void monsoonCloudUpdate(int value)
{
    if(monsoonCloudStart == true)
    {
        monsoonCloudMove += 0.20f * monsoonCloudDirection;
        if(monsoonCloudMove <= -15.0f || monsoonCloudMove >= 15.0f)
        {
            monsoonCloudDirection = -monsoonCloudDirection;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20,monsoonCloudUpdate,0);
}

void monsoonCloud1()
{
    glPushMatrix();
    glTranslatef(monsoonCloudMove,0.0f,0.0f);
    monsoonCircle(13.0f, 42.0f, 1.3f,0.22f, 0.27f, 0.33f);
monsoonCircle(15.0f, 42.0f, 2.0f,0.22f, 0.27f, 0.33f);
monsoonCircle(18.0f, 42.0f, 2.7f,0.22f, 0.27f, 0.33f);
monsoonCircle(21.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(23.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);

    if(monsoonThunderStart == true)
    {
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(17.04f, 39.05f);
        glVertex2f(17.4f, 39.0f);
        glVertex2f(18.2f, 41.0f);
        glVertex2f(17.8f, 41.0f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(17.2f, 39.5f);
        glVertex2f(19.0f, 39.0f);
        glVertex2f(18.9f, 38.6f);
        glVertex2f(17.04f, 39.05f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(19.0f, 39.0f);
        glVertex2f(18.4f, 37.0f);
        glVertex2f(18.68f, 38.6f);
        glVertex2f(17.04f, 39.1f);
        glEnd();
    }
    glPopMatrix();
}

void monsoonCloud2()
{
    glPushMatrix();
    glTranslatef(monsoonCloudMove,0.0f,0.0f);
    monsoonCircle(37.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);
monsoonCircle(39.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(42.0f, 42.0f, 2.7f, 0.22f, 0.27f, 0.33f);
monsoonCircle(45.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(47.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);

    if(monsoonThunderStart == true)
    {
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(41.04f, 39.05f);
        glVertex2f(41.4f, 39.0f);
        glVertex2f(42.2f, 41.0f);
        glVertex2f(41.8f, 41.0f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(41.2f, 39.5f);
        glVertex2f(43.0f, 39.0f);
        glVertex2f(42.9f, 38.6f);
        glVertex2f(41.04f, 39.05f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(43.0f, 39.0f);
        glVertex2f(42.4f, 37.0f);
        glVertex2f(42.68f, 38.6f);
        glVertex2f(41.04f, 39.1f);
        glEnd();
    }
    glPopMatrix();
}

void monsoonCloud3()
{
    glPushMatrix();
    glTranslatef(monsoonCloudMove,0.0f,0.0f);
    monsoonCircle(60.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);
monsoonCircle(62.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(65.0f, 42.0f, 2.7f, 0.22f, 0.27f, 0.33f);
monsoonCircle(68.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(70.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);

    if(monsoonThunderStart == true)
    {
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(64.04f, 39.05f);
        glVertex2f(64.4f, 39.0f);
        glVertex2f(65.2f, 41.0f);
        glVertex2f(64.8f, 41.0f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(64.2f, 39.5f);
        glVertex2f(66.0f, 39.0f);
        glVertex2f(65.9f, 38.6f);
        glVertex2f(64.04f, 39.05f);
        glEnd();
        glColor3f(1.0f, 0.90f, 0.30f);
        glBegin(GL_POLYGON);
        glVertex2f(66.0f, 39.0f);
        glVertex2f(65.4f, 37.0f);
        glVertex2f(65.68f, 38.6f);
        glVertex2f(64.04f, 39.1f);
        glEnd();
    }
    glPopMatrix();
}
void monsoonRainfallUpdate(int val)
{
    if(monsoonRainfallStart == true)
    {
    monsoonRainfall -= 5.0f ;

    if(monsoonRainfall <= 0)
    {
        monsoonRainfall = 20.0f;
    }
    }

    glutPostRedisplay();
    glutTimerFunc(60,monsoonRainfallUpdate,0);

}
void monsoonRain(float x1, float y1,float x2, float y2, float c, float d)
{
    if(monsoonRainfallStart == true)
    {
        float a = 0;
    float b = 0;
    for(int i=0 ; i<6 ; i++)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
        glPushMatrix();
        glTranslatef(monsoonRainfall,monsoonRainfall,0.0f);
        glBegin(GL_LINES);
        glVertex2f(x1+a, y1+b);
        glVertex2f(x2+a, y2+b);
        glEnd();
        a += c;
        b += d;
        glPopMatrix();
    }
    }
}
void displayText(float x, float y, const char* text)
{
    glColor3f(1.0f,1.0f,1.0f);
    glRasterPos2f(x,y);

    for(int i=0 ; text[i] != '\0' ; i++)
    {
        if(text[i] == '\n')
        {
            y -= 1.5f;
            glRasterPos2f(x, y);
        }
        else
        {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
        }
    }
}
void monsoonAdvertisementUpdate(int val)
{
    monsoonAdvertisement += 1;
    if(monsoonAdvertisement > 2)
    {
        monsoonAdvertisement = 0 ;
    }
    glutPostRedisplay();
    glutTimerFunc(2000,monsoonAdvertisementUpdate,0);
}
void monsoonBillboard()
{
    glColor3f(0.95f, 0.55f, 0.15f);
        glBegin(GL_POLYGON);
        glVertex2f(37.0f, 26.0f);
        glVertex2f(43.0f, 26.0f);
        glVertex2f(43.0f, 33.0f);
        glVertex2f(37.0f, 33.0f);
        glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_STRIP);
        glVertex2f(37.0f, 26.0f);
        glVertex2f(43.0f, 26.0f);
        glVertex2f(43.0f, 33.0f);
        glVertex2f(37.0f, 33.0f);
        glVertex2f(37.0f, 26.0f);
        glEnd();


    glColor3f(0.25f, 0.12f, 0.05f);
        glBegin(GL_POLYGON);
        glVertex2f(37.5f, 26.0f);
        glVertex2f(38.0f, 26.0f);
        glVertex2f(38.0f, 23.0f);
        glVertex2f(37.5f, 23.0f);
        glEnd();

    glColor3f(0.25f, 0.12f, 0.05f);
        glBegin(GL_POLYGON);
        glVertex2f(41.8f, 26.0f);
        glVertex2f(42.3f, 26.0f);
        glVertex2f(42.3f, 23.0f);
        glVertex2f(41.8f, 23.0f);
        glEnd();

        if(monsoonAdvertisement == 0)
        {
            displayText(37.5f,31.0f,"Happy\nMonsoon\nDhaka!");
        }

        else if(monsoonAdvertisement == 1)
        {
            displayText(38.0f,31.0f,"Grab\nYour\nCoffee\nNow");
        }

        else if(monsoonAdvertisement == 2)
        {
            displayText(38.0f,31.0f,"Have A\nGreat\nDay!");
        }



}
void monsoonTrafficLightUpdate(int val)
{
    monsoonTrafficLight += 1;
    if(monsoonTrafficLight > 2)
    {
        monsoonTrafficLight = 0;
    }
    glutPostRedisplay();
    glutTimerFunc(2000,monsoonTrafficLightUpdate,0);
}
void monsoonTrafficSignal1()
{
    glColor3f(0.08f, 0.08f, 0.08f);
        glBegin(GL_POLYGON);
        glVertex2f(28.0f, 10.0f);
        glVertex2f(28.35f, 10.0f);
        glVertex2f(28.35f, 11.5f);
        glVertex2f(28.0f, 11.5f);
        glEnd();

    glColor3f(0.35f, 0.35f, 0.35f);
        glBegin(GL_POLYGON);
        glVertex2f(27.4f, 11.5f);
        glVertex2f(29.0f, 11.5f);
        glVertex2f(29.0f, 14.0f);
        glVertex2f(27.4f, 14.0f);
        glEnd();


        if(monsoonTrafficLight == 0)
        {
        monsoonCircle(28.2f, 13.6f, 0.3f, 1.0f, 0.0f, 0.0f); // Red
        monsoonCircle(28.2f, 12.8f, 0.3f, 0.0f, 0.0f, 0.0f);
        monsoonCircle(28.2f, 12.0f, 0.3f, 0.0f, 0.0f, 0.0f);
        monsoonCarStart = false;
        monsoonBusStart = false;
        }

        else if(monsoonTrafficLight == 1)
        {
       monsoonCircle(28.2f, 13.6f, 0.3f, 0.0f, 0.0f, 0.0f);
       monsoonCircle(28.2f, 12.8f, 0.3f, 1.0f, 1.0f, 0.0f); // Yellow
       monsoonCircle(28.2f, 12.0f, 0.3f, 0.0f, 0.0f, 0.0f);
       monsoonCarStart = true;
       monsoonBusStart = true;
        }

        else if(monsoonTrafficLight == 2)
        {
            monsoonCircle(28.2f, 13.6f, 0.3f, 0.0f, 0.0f, 0.0f);
            monsoonCircle(28.2f, 12.8f, 0.3f, 0.0f, 0.0f, 0.0f);
            monsoonCircle(28.2f, 12.0f, 0.3f, 0.0f, 1.0f, 0.0f); // Green
            monsoonCarStart = true;
            monsoonBusStart = true;
        }
        else
        {
            monsoonCarStart = false;
            monsoonBusStart = false;
        }

}
void monsoonTrafficSignal2()
{
    glColor3f(0.08f, 0.08f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(54.0f, 10.0f);
    glVertex2f(54.35f, 10.0f);
    glVertex2f(54.35f, 11.5f);
    glVertex2f(54.0f, 11.5f);
    glEnd();

    glColor3f(0.35f, 0.35f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(53.4f, 11.5f);
    glVertex2f(55.0f, 11.5f);
    glVertex2f(55.0f, 14.0f);
    glVertex2f(53.4f, 14.0f);
    glEnd();

    monsoonCircle(54.2f, 13.6f, 0.3f, 0.0f, 0.0f, 0.0f);
    monsoonCircle(54.2f, 12.8f, 0.3f, 0.0f, 0.0f, 0.0f);
    monsoonCircle(54.2f, 12.0f, 0.3f, 0.0f, 0.0f, 0.0f);
}
void drawMonsoonScene()
{
    monsoonHouse();
    monsoonHouse1();
    monsoonHouse2();
    monsoonHouse3();
    monsoonHouse4();
    monsoonRoad();
    monsoonRoadCrossing();
    monsoonGround1();
    monsoonTree1();
    monsoonTree2();
    monsoonTree3();
    monsoonTree4();
    monsoonTree5();
    monsoonTree6();
    monsoonTree7();
    monsoonTree8();
    monsoonTree9();
    monsoonTree10();
    monsoonLight1();
    monsoonLight2();
    monsoonLight3();
    monsoonStreetLamp1();
    monsoonStreetLamp2();
    monsoonStreetLamp3();
    monsoonCloud1();
    monsoonCloud2();
    monsoonCloud3();
    monsoonRain(3.5f , 34.0f , 4.40f , 38.0f ,15.0f ,0.0f);
    monsoonRain(11.5f , 27.0f , 12.40f , 31.0f ,15.0f ,0.0f);
    monsoonRain(3.5f , 20.0f , 4.40f , 24.0f ,15.0f ,0.0f);
    monsoonRain(11.5f , 14.0f , 12.40f , 17.0f ,15.0f ,0.0f);
    monsoonRain(3.5f , 6.0f , 4.40f , 10.0f ,15.0f ,0.0f);
    monsoonBillboard();
    drawRailway();
    drawTrain(trainX);
    monsoonTrafficSignal1();
    monsoonTrafficSignal2();
    monsoonBus();
    monsoonCar();
}



// ======================================================
// MASTER DISPLAY
// ======================================================

void display()
{
    if(monsoonDay)
    {
        glClearColor(0.40f, 0.55f, 0.65f, 1.0f);
    }
    else
    {
        glClearColor(0.08f, 0.12f, 0.18f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawMonsoonScene();

    glutSwapBuffers();
}


// ======================================================
// ANIMATION  (shared train/smoke)
// ======================================================

void update(int value)
{
    if(animationOn)
    {
        if(trainMoving)
{
    trainX += trainSpeed;
    if(trainX > 85.0f)
    {
        trainX = -55.0f;   // loops back around since this scene never switches away
    }
}
        summerSmoke  += 0.010f;
if(summerSmoke  > 1.0f)  summerSmoke  -= 1.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

void specialKeys(int key, int x, int y)
{
    if(key == GLUT_KEY_RIGHT)
    {
        trainSpeed += 0.01f;
        if(trainSpeed > 0.50f) trainSpeed = 0.50f;
    }
    else if(key == GLUT_KEY_LEFT)
    {
        trainSpeed -= 0.01f;
        if(trainSpeed < 0.02f) trainSpeed = 0.02f;
    }

    glutPostRedisplay();
}
// KEYBOARD

void keyboard(unsigned char key, int x, int y)
{
    if(key == 's' || key == 'S')
    {
        monsoonThunderStart =! monsoonThunderStart;
        monsoonRainfallStart =! monsoonRainfallStart;
        monsoonTreeMove =! monsoonTreeMove;
        monsoonCloudStart =!monsoonCloudStart;
    }
    else if(key == 't' || key == 'T')
    {
        animationOn = !animationOn;
        trainMoving = !trainMoving;
    }
    else if(key == 'r' || key == 'R')
    {
        //trainX = -55.0f;
        summerSmoke = 0.0f;
        //monsoonRainfallStart = !monsoonRainfallStart;
    }
    else if(key == 'b' || key == 'B')
    {
        monsoonBusStart = !monsoonBusStart;
    }
    else if(key == ' ')
    {
        monsoonDay = !monsoonDay;
    }
    else if(key == 'c' || key == 'C')
    {
        monsoonCarStart = !monsoonCarStart; // monsoon
    }
    else if(key == 'l' || key == 'L')
    {
        monsoonLightStart = !monsoonLightStart;
    }
    else if(key == 'k' || key == 'K')
    {
        monsoonCloudStart = !monsoonCloudStart;
    }
    else if(key == 'w' || key == 'W')
    {
        monsoonTreeMove = !monsoonTreeMove;
    }
    else if(key == 27)
    {
        exit(0);
    }

    glutPostRedisplay();
}



// MOUSE


void mouse(int button, int state, int x, int y)
{
    if(state != GLUT_DOWN) return;

    int winW = glutGet(GLUT_WINDOW_WIDTH);
    int winH = glutGet(GLUT_WINDOW_HEIGHT);
    if(winW <= 0) winW = 1280;
    if(winH <= 0) winH = 720;

    float wx = ((float)x / (float)winW) * 80.0f;
    float wy = ((float)(winH - y) / (float)winH) * 45.0f;

    if(button == GLUT_LEFT_BUTTON)
    {
        //rain toggling
        monsoonRainfallStart = !monsoonRainfallStart;
    }
    else if(button == GLUT_RIGHT_BUTTON)
    {
        // Monsoon: right click toggles thunder
        monsoonThunderStart = !monsoonThunderStart;
    }

    glutPostRedisplay();
}


// ======================================================
// MAIN
// ======================================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(80, 40);
    glutCreateWindow("Rural Train Journey - Monsoon");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 80.0, 0.0, 45.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);

    glutTimerFunc(20, update, 0);
    glutTimerFunc(20, monsoonCarUpdate, 0);
    glutTimerFunc(20, monsoonBusUpdate, 0);
    glutTimerFunc(20, monsoonCloudUpdate, 0);
    glutTimerFunc(20, monsoonTreeUpdate,0);
    glutTimerFunc(60, monsoonRainfallUpdate,0);
    glutTimerFunc(2000, monsoonAdvertisementUpdate,0);
    glutTimerFunc(2000,monsoonTrafficLightUpdate,0);

    glutMainLoop();
    return 0;
}
