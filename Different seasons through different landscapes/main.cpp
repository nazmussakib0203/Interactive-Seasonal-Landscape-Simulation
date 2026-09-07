#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>

using namespace std;

int  currentScene   = 0;
const int sceneNums = 3;      // 0 = Summer, 1 = Monsoon


// SHARED GLOBAL VARIABLES  (train + master animation switch)

float trainX     = -55.0f;
float trainSpeed = 2.0f;

bool animationOn = true;   // S : master start / pause
bool trainMoving = true;   // T : train start / stop

float summerSmoke = 0.0f;  // smoke rise / fade phase (0..1) - used by drawTrain

// ======================================================
// SPRING-SCENE GLOBAL VARIABLES
// ======================================================

bool  nightMode    = false;   // N key / right click : day-night

// ======================================================
// SUMMER-SCENE GLOBAL VARIABLES
// ======================================================

bool  carMoving   = true;   // C : summer car start / stop
bool  windOn      = true;   // X : tree / wind sway
bool  sunBright   = true;   // right click on sun

float summerCarX   = 55.0f;
float summerCloudX = 0.0f;
float summerSway   = 0.0f;
float summerRiverX = 0.0f;
float summerWing   = 0.0f;


// ======================================================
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
// CIRCLE HELPERS  (shared)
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
// COMMON RAILWAY TRACK  (y = 17 .. 20)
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

// ======================================================
// ======================================================
// SPRING SCENE FUNCTIONS
// ======================================================
// ======================================================

// boat
bool  boatMoving   = true;    // SPACE key
float boatX        = 22.0f;
float boatSpeed    = 0.035f;

// butterflies
bool  butterflyMoving   = true;   // B key
float butterflySpeed    = 0.025f;
float butterfly1X       = 8.0f;
float butterfly2X       = 27.0f;
float butterfly3X       = 47.0f;
float butterfly4X       = 67.0f;
int   butterflyDirection = 1;

// birds
bool  birdsMoving  = true;    // P key
float birdsX       = -10.0f;
float birdsSpeed   = 0.035f;

// clouds
float cloud1X = -8.0f;
float cloud2X = 23.0f;
float cloud3X = 51.0f;
float cloudSpeed = 0.008f;

// rain
bool  rainMode   = false;     // Y key
float rainOffset = 0.0f;

// ---------------------------------------------------------
// BASIC SHAPES
// ---------------------------------------------------------

void drawQuad(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}


// ---------------------------------------------------------
// SKY OBJECTS
// ---------------------------------------------------------

void drawSun()
{
    glColor3f(1.0f, 0.82f, 0.05f);
    drawCircle(72.0f, 38.0f, 3.5f);

    glColor3f(1.0f, 0.75f, 0.05f);
    glBegin(GL_LINES);
    glVertex2f(72.0f, 42.0f);  glVertex2f(72.0f, 44.0f);
    glVertex2f(76.0f, 38.0f);  glVertex2f(78.0f, 38.0f);
    glVertex2f(68.0f, 38.0f);  glVertex2f(66.0f, 38.0f);
    glVertex2f(74.5f, 40.5f);  glVertex2f(76.0f, 42.0f);
    glVertex2f(69.5f, 40.5f);  glVertex2f(68.0f, 42.0f);
    glVertex2f(74.5f, 35.5f);  glVertex2f(76.0f, 34.0f);
    glVertex2f(69.5f, 35.5f);  glVertex2f(68.0f, 34.0f);
    glEnd();
}

void drawMoon()
{
    glColor3f(0.92f, 0.92f, 0.75f);
    drawCircle(72.0f, 38.0f, 3.2f);

    glColor3f(0.04f, 0.07f, 0.16f);
    drawCircle(73.2f, 39.0f, 2.8f);
}

void drawStars()
{
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(8.0f,  39.0f, 0.12f);
    drawCircle(16.0f, 35.0f, 0.15f);
    drawCircle(28.0f, 41.0f, 0.12f);
    drawCircle(40.0f, 37.0f, 0.14f);
    drawCircle(52.0f, 41.0f, 0.12f);
    drawCircle(62.0f, 35.0f, 0.15f);
    drawCircle(77.0f, 42.0f, 0.15f);
    drawCircle(68.0f, 44.0f, 0.15f);
    drawCircle(39.0f, 44.0f, 0.15f);
}

void drawCloud(float x, float y, float s)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x,          y,          2.0f * s);
    drawCircle(x + 2.2f*s, y + 0.8f*s, 2.7f * s);
    drawCircle(x + 5.0f*s, y + 0.3f*s, 2.2f * s);
    drawCircle(x + 7.0f*s, y - 0.2f*s, 1.6f * s);
    drawQuad(x - 1.2f*s, y - 1.1f*s, x + 8.0f*s, y + 0.2f*s);
}


// ---------------------------------------------------------
// GROUND / RIVER / HILLS
// ---------------------------------------------------------

void drawRiverAndGround()
{
    // ground
    if(nightMode)
        glColor3f(0.10f, 0.34f, 0.10f);
    else
        glColor3f(0.25f, 0.62f, 0.18f);
    drawQuad(0.0f, 0.0f, 80.0f, 17.0f);

    // river
    if(nightMode)
        glColor3f(0.02f, 0.16f, 0.32f);
    else
        glColor3f(0.03f, 0.42f, 0.78f);

    glBegin(GL_POLYGON);
    glVertex2f(0.0f,  0.0f);
    glVertex2f(80.0f, 0.0f);
    glVertex2f(80.0f, 7.0f);
    glVertex2f(70.0f, 7.5f);
    glVertex2f(60.0f, 7.0f);
    glVertex2f(50.0f, 7.5f);
    glVertex2f(40.0f, 7.0f);
    glVertex2f(30.0f, 7.5f);
    glVertex2f(20.0f, 7.0f);
    glVertex2f(10.0f, 7.5f);
    glVertex2f(0.0f,  7.0f);
    glEnd();

    // water lines
    glColor3f(0.40f, 0.78f, 0.98f);
    glBegin(GL_LINES);
    glVertex2f(4.0f,  5.4f);  glVertex2f(13.0f, 5.4f);
    glVertex2f(18.0f, 3.5f);  glVertex2f(28.0f, 3.5f);
    glVertex2f(34.0f, 5.7f);  glVertex2f(44.0f, 5.7f);
    glVertex2f(51.0f, 4.0f);  glVertex2f(61.0f, 4.0f);
    glVertex2f(66.0f, 5.6f);  glVertex2f(77.0f, 5.6f);
    glEnd();
}

void drawHills()
{
    if(nightMode) glColor3f(0.12f, 0.30f, 0.17f);
    else          glColor3f(0.30f, 0.60f, 0.32f);
    drawTriangle(0.0f, 20.0f, 18.0f, 35.0f, 38.0f, 20.0f);

    if(nightMode) glColor3f(0.16f, 0.36f, 0.18f);
    else          glColor3f(0.38f, 0.66f, 0.36f);
    drawTriangle(25.0f, 20.0f, 48.0f, 37.0f, 70.0f, 20.0f);

    if(nightMode) glColor3f(0.10f, 0.28f, 0.15f);
    else          glColor3f(0.25f, 0.55f, 0.28f);
    drawTriangle(52.0f, 20.0f, 68.0f, 33.0f, 80.0f, 20.0f);
}
// ---------------------------------------------------------
// HOUSE (door centered, parameterized)
// ---------------------------------------------------------

void drawHouse(float cx, float baseY, float w, float h,
               float r, float g, float b,
               float roofR, float roofG, float roofB)
{
    float left  = cx - w / 2.0f;
    float right = cx + w / 2.0f;
    float top   = baseY + h;

    // body
    glColor3f(r, g, b);
    drawQuad(left, baseY, right, top);

    // roof
    glColor3f(roofR, roofG, roofB);
    drawTriangle(left - 0.8f, top, cx, top + 4.0f, right + 0.8f, top);

    // center door
    glColor3f(0.25f, 0.12f, 0.06f);
    float doorW = w * 0.24f;
    float doorH = h * 0.55f;
    drawQuad(cx - doorW/2.0f, baseY, cx + doorW/2.0f, baseY + doorH);

    // windows
    float winW = w * 0.20f;
    float winH = h * 0.24f;
    glColor3f(0.90f, 0.85f, 0.35f);
    drawQuad(left + w*0.15f, baseY + h*0.48f, left + w*0.15f + winW, baseY + h*0.48f + winH);
    drawQuad(right - w*0.15f - winW, baseY + h*0.48f, right - w*0.15f, baseY + h*0.48f + winH);
}


// ---------------------------------------------------------
// TREES
// ---------------------------------------------------------

void drawSmallTree(float x, float y, float s)
{
    glColor3f(0.30f, 0.16f, 0.07f);
    drawQuad(x - 0.30f*s, y, x + 0.30f*s, y + 2.8f*s);

    glColor3f(0.12f, 0.48f, 0.12f);
    drawCircle(x,          y + 3.3f*s, 1.25f*s);
    drawCircle(x - 0.9f*s, y + 3.0f*s, 1.0f*s);
    drawCircle(x + 0.9f*s, y + 3.0f*s, 1.0f*s);

    glColor3f(0.20f, 0.62f, 0.18f);
    drawCircle(x, y + 4.0f*s, 0.85f*s);
}


// ---------------------------------------------------------
// BENCH / LAMP POST / SIGN
// ---------------------------------------------------------

void drawBench(float x, float y)
{
    glColor3f(0.38f, 0.18f, 0.07f);
    drawQuad(x - 3.0f, y + 1.5f, x + 3.0f, y + 2.2f);
    drawQuad(x - 3.0f, y + 3.0f, x + 3.0f, y + 3.7f);
    drawQuad(x - 2.4f, y,        x - 1.8f, y + 1.5f);
    drawQuad(x + 1.8f, y,        x + 2.4f, y + 1.5f);
}

void drawLampPost(float x, float y)
{
    glColor3f(0.10f, 0.10f, 0.10f);
    drawQuad(x - 0.16f, y, x + 0.16f, y + 6.0f);
    drawQuad(x - 0.65f, y + 5.7f, x + 0.65f, y + 6.05f);

    if(nightMode) glColor3f(1.0f, 0.90f, 0.30f);
    else          glColor3f(0.85f, 0.85f, 0.68f);
    drawCircle(x, y + 5.5f, 0.65f);

    glColor3f(0.10f, 0.10f, 0.10f);
    drawQuad(x - 0.5f, y - 0.2f, x + 0.5f, y);
}

void drawSign(float x, float y)
{
    glColor3f(0.30f, 0.15f, 0.06f);
    drawQuad(x - 0.18f, y, x + 0.18f, y + 4.0f);

    glColor3f(0.82f, 0.55f, 0.20f);
    drawQuad(x - 2.5f, y + 3.0f, x + 2.5f, y + 5.0f);
}


// ---------------------------------------------------------
// BUSH / FLOWER
// ---------------------------------------------------------

void drawBush(float x, float y, float s)
{
    glColor3f(0.10f, 0.45f, 0.10f);
    drawCircle(x,           y,           s);
    drawCircle(x + 1.5f*s,  y + 0.3f*s,  0.9f*s);
    drawCircle(x - 1.5f*s,  y + 0.2f*s,  0.85f*s);

    glColor3f(0.18f, 0.60f, 0.15f);
    drawCircle(x + 0.5f*s, y + 0.7f*s, 0.65f*s);
}

void drawBushRow()
{
    // row of small bushes running along the railway
    for(float x = 2.0f; x <= 78.0f; x += 4.0f)
    {
        float y = 14.9f + 0.1f * ((int)(x) % 2);
        drawBush(x, y, 0.8f);
    }
}

void drawFlower(float x, float y, float r, float g, float b, float s)
{
    glColor3f(r, g, b);
    drawCircle(x - s*0.75f, y,          s);
    drawCircle(x + s*0.75f, y,          s);
    drawCircle(x,           y + s*0.75f, s);
    drawCircle(x,           y - s*0.75f, s);

    glColor3f(1.0f, 0.85f, 0.10f);
    drawCircle(x, y, s*0.55f);
}

void drawFlowerPatch(float x, float y)
{
    drawBush(x,        y,       0.75f);
    drawBush(x + 2.4f, y + 0.1f, 0.9f);
    drawBush(x + 4.8f, y,       0.75f);

    drawFlower(x,        y + 0.5f, 0.45f, 0.15f, 0.45f, 0.42f);
    drawFlower(x + 1.6f, y + 0.9f, 0.95f, 0.20f, 0.20f, 0.48f);
    drawFlower(x + 3.2f, y + 0.3f, 1.0f,  0.80f, 0.10f, 0.40f);
    drawFlower(x + 4.8f, y + 0.8f, 0.95f, 0.95f, 0.95f, 0.43f);
    drawFlower(x + 6.2f, y + 0.3f, 0.70f, 0.30f, 0.85f, 0.43f);
}


// ---------------------------------------------------------
// RIVER ROCKS
// ---------------------------------------------------------

void drawRock(float x, float y, float s)
{
    glColor3f(0.38f, 0.38f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(x - s,        y);
    glVertex2f(x - s*0.6f,   y + s*0.7f);
    glVertex2f(x + 0.2f*s,   y + s);
    glVertex2f(x + s,        y + s*0.4f);
    glVertex2f(x + s*0.8f,   y);
    glVertex2f(x + 0.2f*s,   y - s*0.15f);
    glEnd();
}

void drawRiverRocks()
{
    drawRock(3.0f,  7.0f, 0.8f);
    drawRock(11.0f, 7.2f, 0.55f);
    drawRock(18.0f, 7.0f, 0.7f);
    drawRock(30.0f, 7.2f, 0.55f);
    drawRock(41.0f, 7.0f, 0.75f);
    drawRock(53.0f, 7.2f, 0.6f);
    drawRock(65.0f, 7.0f, 0.75f);
    drawRock(76.0f, 7.2f, 0.55f);
}


// ---------------------------------------------------------
// BOAT
// ---------------------------------------------------------

void drawBoat(float x, float y)
{
    float s = 1.45f;

    glColor3f(0.42f, 0.20f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 2.6f*s, y + 0.8f*s);
    glVertex2f(x + 2.6f*s, y + 0.8f*s);
    glVertex2f(x + 1.6f*s, y);
    glVertex2f(x - 1.6f*s, y);
    glEnd();

    glColor3f(0.18f, 0.08f, 0.03f);
    drawQuad(x - 1.0f*s, y + 0.8f*s, x + 1.0f*s, y + 1.5f*s);

    glColor3f(0.10f, 0.10f, 0.10f);
    glBegin(GL_LINES);
    glVertex2f(x, y + 1.5f*s);
    glVertex2f(x, y + 4.0f*s);
    glEnd();

    glColor3f(0.95f, 0.95f, 0.95f);
    drawTriangle(x, y + 1.8f*s, x + 1.8f*s, y + 2.5f*s, x, y + 3.8f*s);
}


// ---------------------------------------------------------
// BUTTERFLY / BIRDS
// ---------------------------------------------------------

void drawButterfly(float x, float y)
{
    glColor3f(0.10f, 0.10f, 0.10f);
    drawQuad(x - 0.12f, y - 0.55f, x + 0.12f, y + 0.55f);

    glColor3f(0.95f, 0.20f, 0.55f);
    drawCircle(x - 0.65f, y + 0.25f, 0.55f);
    drawCircle(x - 0.65f, y - 0.25f, 0.45f);

    glColor3f(0.95f, 0.55f, 0.20f);
    drawCircle(x + 0.65f, y + 0.25f, 0.55f);
    drawCircle(x + 0.65f, y - 0.25f, 0.45f);

    glColor3f(0.10f, 0.10f, 0.10f);
    glBegin(GL_LINES);
    glVertex2f(x - 0.05f, y + 0.5f);  glVertex2f(x - 0.35f, y + 0.9f);
    glVertex2f(x + 0.05f, y + 0.5f);  glVertex2f(x + 0.35f, y + 0.9f);
    glEnd();
}

void drawBirds(float x)
{
    glColor3f(0.05f, 0.05f, 0.05f);

    glBegin(GL_LINE_STRIP);
    glVertex2f(x,        35.0f);
    glVertex2f(x + 1.0f, 36.0f);
    glVertex2f(x + 2.0f, 35.0f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(x + 4.0f, 33.0f);
    glVertex2f(x + 5.0f, 34.0f);
    glVertex2f(x + 6.0f, 33.0f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(x + 8.0f,  36.0f);
    glVertex2f(x + 9.0f,  37.0f);
    glVertex2f(x + 10.0f, 36.0f);
    glEnd();
}


// ---------------------------------------------------------
// RAIN
// ---------------------------------------------------------

void drawRain()
{
    glColor3f(0.65f, 0.85f, 1.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 70; i++)
    {
        float x = (float)((i*17) % 80) + fmod(rainOffset, 4.0f);
        float y = (float)((i*11) % 45);
        glVertex2f(x,        y);
        glVertex2f(x - 0.7f, y - 2.0f);
    }
    glEnd();
}
void boatUpdate(int value)
{
    if(boatMoving)
    {
        boatX += boatSpeed;
        if(boatX > 74.0f) boatX = -4.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, boatUpdate, 0);
}

void butterflyUpdate(int value)
{
    if(butterflyMoving && !nightMode)
    {
        butterfly1X += butterflySpeed * butterflyDirection;
        if(butterfly1X > 20.0f) butterflyDirection = -1;
        if(butterfly1X < 5.0f)  butterflyDirection = 1;

        butterfly2X += butterflySpeed * 0.9f;
        butterfly3X += butterflySpeed * 0.75f;
        butterfly4X += butterflySpeed * 0.85f;

        if(butterfly2X > 36.0f) butterfly2X = 20.0f;
        if(butterfly3X > 58.0f) butterfly3X = 42.0f;
        if(butterfly4X > 78.0f) butterfly4X = 60.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, butterflyUpdate, 0);
}

void birdsUpdate(int value)
{
    if(birdsMoving && !nightMode)
    {
        birdsX += birdsSpeed;
        if(birdsX > 80.0f) birdsX = -20.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, birdsUpdate, 0);
}

void cloudUpdate(int value)
{
    if(!nightMode)
    {
        cloud1X += cloudSpeed;
        cloud2X += cloudSpeed;
        cloud3X += cloudSpeed;

        if(cloud1X > 82.0f) cloud1X = -12.0f;
        if(cloud2X > 82.0f) cloud2X = -12.0f;
        if(cloud3X > 82.0f) cloud3X = -12.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, cloudUpdate, 0);
}

void rainUpdate(int value)
{
    if(rainMode)
    {
        rainOffset += 0.18f;
        if(rainOffset > 6.0f) rainOffset = 0.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, rainUpdate, 0);
}
void drawSpringScene()
{
    drawRiverAndGround();
    drawHills();

    // houses (base = 20.35, sits just above the railway top)
    drawHouse(4.5f,  20.35f, 8.0f, 5.5f, 0.95f,0.65f,0.35f, 0.68f,0.10f,0.06f);
    drawHouse(16.75f,20.35f, 7.5f, 5.5f, 0.55f,0.75f,0.35f, 0.45f,0.12f,0.08f);
    drawHouse(29.75f,20.35f, 7.5f, 5.4f, 0.45f,0.65f,0.85f, 0.65f,0.25f,0.12f);
    drawHouse(42.75f,20.35f, 7.5f, 5.5f, 0.95f,0.55f,0.55f, 0.55f,0.15f,0.25f);
    drawHouse(55.75f,20.35f, 7.5f, 5.5f, 0.95f,0.65f,0.35f, 0.68f,0.10f,0.06f);
    drawHouse(68.75f,20.35f, 7.5f, 5.5f, 0.55f,0.75f,0.35f, 0.45f,0.12f,0.08f);

    // small trees between houses
    drawSmallTree(10.5f, 20.35f, 0.65f);
    drawSmallTree(23.0f, 20.35f, 0.60f);
    drawSmallTree(36.0f, 20.35f, 0.65f);
    drawSmallTree(49.0f, 20.35f, 0.60f);
    drawSmallTree(62.0f, 20.35f, 0.65f);
    drawSmallTree(76.0f, 20.35f, 0.60f);

    // bench / lamps / sign
    drawBench(31.0f, 20.35f);
    drawLampPost(8.5f,  20.35f);
    drawLampPost(72.5f, 20.35f);
    drawSign(78.0f, 20.35f);

    // bushes beside railway
    drawBushRow();

    drawRailway();
    drawTrain(trainX);
    drawRiverRocks();
    drawBoat(boatX, 2.0f);

    drawFlowerPatch(2.0f,  9.0f);
    drawFlowerPatch(28.0f, 9.0f);
    drawFlowerPatch(55.0f, 9.0f);

    if(!nightMode)
    {
        drawButterfly(butterfly1X, 15.9f);
        drawButterfly(butterfly2X, 15.5f);
        drawButterfly(butterfly3X, 16.0f);
        drawButterfly(butterfly4X, 15.6f);
        drawBirds(birdsX);
    }
}


// ======================================================
// ======================================================
// SUMMER SCENE FUNCTIONS
// ======================================================
// ======================================================

void summerSky()
{
    glBegin(GL_QUADS);
    glColor3f(0.20f, 0.52f, 0.95f);
    glVertex2f(0.0f,  45.0f);
    glVertex2f(80.0f, 45.0f);
    glColor3f(0.58f, 0.82f, 1.0f);
    glVertex2f(80.0f, 20.0f);
    glVertex2f(0.0f,  20.0f);
    glEnd();
}

void summerSun()
{
    float cx = 11.0f;
    float cy = 39.0f;
    float r  = 3.0f;

    if(sunBright)
    {
        glColor3f(1.0f, 0.95f, 0.55f);
        drawCircle(cx, cy, r + 1.4f);

        glColor3f(1.0f, 0.90f, 0.05f);
        glLineWidth(2.5f);
        glBegin(GL_LINES);
        for(int i = 0; i < 12; i++)
        {
            float a = 2.0f * 3.14159f * i / 12;
            glVertex2f(cx + (r + 0.6f) * cos(a), cy + (r + 0.6f) * sin(a));
            glVertex2f(cx + (r + 3.0f) * cos(a), cy + (r + 3.0f) * sin(a));
        }
        glEnd();

        glColor3f(1.0f, 0.85f, 0.0f);
        drawCircle(cx, cy, r);
    }
    else
    {
        glColor3f(0.55f, 0.55f, 0.50f);
        drawCircle(cx, cy, r + 0.6f);
        glColor3f(0.72f, 0.60f, 0.20f);
        drawCircle(cx, cy, r);
    }
}

void summerCloud(float x, float y, float s)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x,            y,            1.6f * s);
    drawCircle(x + 1.8f * s, y + 0.4f * s, 2.0f * s);
    drawCircle(x + 3.8f * s, y,            1.6f * s);
    drawCircle(x + 1.9f * s, y - 0.6f * s, 1.7f * s);
}

void summerClouds()
{
    float o = summerCloudX;
    float x1 = 10.0f + o;  if(x1 > 84.0f) x1 -= 90.0f;
    float x2 = 38.0f + o;  if(x2 > 84.0f) x2 -= 90.0f;
    float x3 = 62.0f + o;  if(x3 > 84.0f) x3 -= 90.0f;

    summerCloud(x1, 40.0f, 1.1f);
    summerCloud(x2, 42.0f, 0.9f);
    summerCloud(x3, 38.0f, 1.2f);
}

void summerBird(float x, float y, float s)
{
    glColor3f(0.12f, 0.12f, 0.12f);
    glLineWidth(2.0f);
    float w = 0.6f + 0.3f * sin(summerWing);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x - 1.2f * s, y);
    glVertex2f(x,            y + w * s);
    glVertex2f(x + 1.2f * s, y);
    glEnd();
}

void summerBirds()
{
    summerBird(46.0f, 36.0f, 1.0f);
    summerBird(49.0f, 37.0f, 0.9f);
    summerBird(52.0f, 35.5f, 1.0f);
    summerBird(48.0f, 34.5f, 0.8f);
    summerBird(51.0f, 34.0f, 0.9f);
}

void summerMountains()
{
    glColor3f(0.16f, 0.50f, 0.28f);
    glBegin(GL_TRIANGLES);
    glVertex2f(2.0f, 29.0f);  glVertex2f(20.0f, 41.0f);  glVertex2f(36.0f, 29.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(26.0f, 29.0f); glVertex2f(44.0f, 42.0f);  glVertex2f(60.0f, 29.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(50.0f, 29.0f); glVertex2f(66.0f, 40.0f);  glVertex2f(80.0f, 29.0f);
    glEnd();

    glColor3f(0.25f, 0.64f, 0.32f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-4.0f, 28.0f); glVertex2f(12.0f, 38.0f);  glVertex2f(28.0f, 28.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(20.0f, 28.0f); glVertex2f(38.0f, 39.0f);  glVertex2f(56.0f, 28.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(48.0f, 28.0f); glVertex2f(64.0f, 37.0f);  glVertex2f(82.0f, 28.0f);
    glEnd();
}

void summerFarGround()
{
    glColor3f(0.40f, 0.75f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  20.0f);
    glVertex2f(80.0f, 20.0f);
    glVertex2f(80.0f, 30.5f);
    glVertex2f(0.0f,  30.5f);
    glEnd();
}

void summerDistantTree(float x, float y, float s)
{
    glColor3f(0.32f, 0.24f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.2f * s, y);
    glVertex2f(x + 0.2f * s, y);
    glVertex2f(x + 0.2f * s, y + 1.0f * s);
    glVertex2f(x - 0.2f * s, y + 1.0f * s);
    glEnd();

    glColor3f(0.18f, 0.55f, 0.26f);
    drawCircle(x,            y + 1.6f * s, 1.0f * s);
    drawCircle(x - 0.8f * s, y + 1.1f * s, 0.8f * s);
    drawCircle(x + 0.8f * s, y + 1.1f * s, 0.8f * s);
    drawCircle(x,            y + 2.3f * s, 0.8f * s);
}

void summerDistantTrees()
{
    summerDistantTree(3.0f,  29.6f, 1.0f);
    summerDistantTree(8.0f,  29.8f, 0.8f);
    summerDistantTree(14.0f, 29.6f, 1.0f);
    summerDistantTree(21.0f, 29.9f, 0.7f);
    summerDistantTree(50.0f, 29.9f, 0.7f);
    summerDistantTree(55.0f, 29.6f, 1.0f);
    summerDistantTree(61.0f, 29.8f, 0.8f);
    summerDistantTree(68.0f, 29.6f, 1.0f);
    summerDistantTree(74.0f, 29.9f, 0.7f);
    summerDistantTree(79.0f, 29.7f, 0.9f);
    summerDistantTree(11.0f, 30.1f, 0.6f);
    summerDistantTree(27.0f, 30.0f, 0.6f);
    summerDistantTree(33.0f, 30.1f, 0.6f);
    summerDistantTree(38.0f, 30.0f, 0.6f);
    summerDistantTree(43.0f, 30.1f, 0.6f);
    summerDistantTree(46.0f, 30.0f, 0.6f);
    summerDistantTree(58.0f, 30.1f, 0.6f);
    summerDistantTree(65.0f, 30.1f, 0.6f);
    summerDistantTree(71.0f, 30.0f, 0.6f);
}

void summerDistantField()
{
    glColor3f(0.90f, 0.82f, 0.18f);
    glBegin(GL_QUADS); glVertex2f(0.0f,  26.0f); glVertex2f(14.0f, 26.0f); glVertex2f(14.0f, 30.5f); glVertex2f(0.0f,  30.5f); glEnd();

    glColor3f(0.55f, 0.76f, 0.16f);
    glBegin(GL_QUADS); glVertex2f(14.0f, 26.0f); glVertex2f(27.0f, 26.0f); glVertex2f(27.0f, 30.5f); glVertex2f(14.0f, 30.5f); glEnd();

    glColor3f(0.72f, 0.80f, 0.20f);
    glBegin(GL_QUADS); glVertex2f(27.0f, 26.0f); glVertex2f(40.0f, 26.0f); glVertex2f(40.0f, 30.5f); glVertex2f(27.0f, 30.5f); glEnd();

    glColor3f(0.86f, 0.80f, 0.30f);
    glBegin(GL_QUADS); glVertex2f(40.0f, 26.0f); glVertex2f(54.0f, 26.0f); glVertex2f(54.0f, 30.5f); glVertex2f(40.0f, 30.5f); glEnd();

    glColor3f(0.55f, 0.76f, 0.16f);
    glBegin(GL_QUADS); glVertex2f(54.0f, 26.0f); glVertex2f(67.0f, 26.0f); glVertex2f(67.0f, 30.5f); glVertex2f(54.0f, 30.5f); glEnd();

    glColor3f(0.90f, 0.82f, 0.18f);
    glBegin(GL_QUADS); glVertex2f(67.0f, 26.0f); glVertex2f(80.0f, 26.0f); glVertex2f(80.0f, 30.5f); glVertex2f(67.0f, 30.5f); glEnd();
}

void summerHouseA(float x, float y, float r, float g, float b)
{
    glColor3f(0.94f, 0.87f, 0.68f);
    glBegin(GL_QUADS);
    glVertex2f(x,        y);
    glVertex2f(x + 3.0f, y);
    glVertex2f(x + 3.0f, y + 1.8f);
    glVertex2f(x,        y + 1.8f);
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.4f, y + 1.8f);
    glVertex2f(x + 3.4f, y + 1.8f);
    glVertex2f(x + 1.5f, y + 3.0f);
    glEnd();

    glColor3f(0.35f, 0.20f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x + 1.2f, y);
    glVertex2f(x + 1.8f, y);
    glVertex2f(x + 1.8f, y + 1.1f);
    glVertex2f(x + 1.2f, y + 1.1f);
    glEnd();
}

void summerHouseB(float x, float y, float r, float g, float b)
{
    glColor3f(0.90f, 0.84f, 0.64f);
    glBegin(GL_QUADS);
    glVertex2f(x,        y);
    glVertex2f(x + 4.0f, y);
    glVertex2f(x + 4.0f, y + 1.6f);
    glVertex2f(x,        y + 1.6f);
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.3f, y + 1.6f);
    glVertex2f(x + 4.3f, y + 1.6f);
    glVertex2f(x + 3.3f, y + 2.6f);
    glVertex2f(x + 0.7f, y + 2.6f);
    glEnd();

    glColor3f(0.30f, 0.30f, 0.42f);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.5f, y + 0.5f);
    glVertex2f(x + 1.3f, y + 0.5f);
    glVertex2f(x + 1.3f, y + 1.2f);
    glVertex2f(x + 0.5f, y + 1.2f);
    glEnd();
    glColor3f(0.35f, 0.20f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x + 2.6f, y);
    glVertex2f(x + 3.3f, y);
    glVertex2f(x + 3.3f, y + 1.0f);
    glVertex2f(x + 2.6f, y + 1.0f);
    glEnd();
}

void summerHouseC(float x, float y, float r, float g, float b)
{
    glColor3f(0.92f, 0.86f, 0.66f);
    glBegin(GL_QUADS);
    glVertex2f(x,        y);
    glVertex2f(x + 2.6f, y);
    glVertex2f(x + 2.6f, y + 2.0f);
    glVertex2f(x,        y + 2.0f);
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.4f, y + 2.0f);
    glVertex2f(x + 3.0f, y + 2.0f);
    glVertex2f(x + 1.3f, y + 3.4f);
    glEnd();

    glColor3f(0.55f, 0.35f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2f(x + 1.9f, y + 2.6f);
    glVertex2f(x + 2.4f, y + 2.6f);
    glVertex2f(x + 2.4f, y + 3.4f);
    glVertex2f(x + 1.9f, y + 3.4f);
    glEnd();

    glColor3f(0.35f, 0.20f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.9f, y);
    glVertex2f(x + 1.6f, y);
    glVertex2f(x + 1.6f, y + 1.1f);
    glVertex2f(x + 0.9f, y + 1.1f);
    glEnd();
}

void summerHouses()
{
    summerHouseA(22.0f, 26.4f, 0.80f, 0.15f, 0.12f);
    summerHouseB(26.0f, 26.4f, 0.85f, 0.45f, 0.12f);
    summerHouseA(31.5f, 26.4f, 0.55f, 0.33f, 0.16f);
    summerHouseC(36.0f, 26.4f, 0.55f, 0.55f, 0.55f);
    summerHouseB(40.0f, 26.4f, 0.80f, 0.18f, 0.12f);
    summerHouseA(46.0f, 26.4f, 0.85f, 0.45f, 0.12f);
}

void summerTree(float x, float y, float s)
{
    glColor3f(0.42f, 0.26f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.35f * s, y);
    glVertex2f(x + 0.35f * s, y);
    glVertex2f(x + 0.35f * s, y + 2.6f * s);
    glVertex2f(x - 0.35f * s, y + 2.6f * s);
    glEnd();

    float sO = windOn ? sin(summerSway) * 0.35f : 0.0f;
    glColor3f(0.10f, 0.58f, 0.14f);
    drawCircle(x + sO,            y + 3.2f * s, 1.6f * s);
    drawCircle(x - 1.2f * s + sO, y + 2.6f * s, 1.3f * s);
    drawCircle(x + 1.2f * s + sO, y + 2.6f * s, 1.3f * s);
    drawCircle(x + sO,            y + 4.0f * s, 1.2f * s);
}

void summerPalm(float x, float y, float s)
{
    glColor3f(0.48f, 0.30f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.25f * s, y);
    glVertex2f(x + 0.25f * s, y);
    glVertex2f(x + 0.12f * s, y + 4.0f * s);
    glVertex2f(x - 0.12f * s, y + 4.0f * s);
    glEnd();

    float sO = windOn ? sin(summerSway) * 0.45f : 0.0f;
    float ty = y + 4.0f * s;
    glColor3f(0.08f, 0.52f, 0.16f);

    glBegin(GL_TRIANGLES);
    glVertex2f(x, ty); glVertex2f(x - 2.8f * s + sO, ty + 1.0f * s); glVertex2f(x - 2.3f * s + sO, ty - 0.5f * s);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x, ty); glVertex2f(x + 2.8f * s + sO, ty + 1.0f * s); glVertex2f(x + 2.3f * s + sO, ty - 0.5f * s);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x, ty); glVertex2f(x - 1.7f * s + sO, ty + 2.1f * s); glVertex2f(x - 0.5f * s + sO, ty + 1.4f * s);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x, ty); glVertex2f(x + 1.7f * s + sO, ty + 2.1f * s); glVertex2f(x + 0.5f * s + sO, ty + 1.4f * s);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x, ty); glVertex2f(x + sO, ty + 2.4f * s); glVertex2f(x + 0.7f * s + sO, ty + 1.2f * s);
    glEnd();
}

void summerBackTrees()
{
    summerPalm(8.0f,  25.8f, 0.9f);
    summerTree(17.0f, 26.0f, 0.9f);
    summerTree(50.0f, 26.0f, 0.8f);
    summerPalm(54.0f, 25.8f, 0.9f);
    summerTree(67.0f, 26.0f, 0.9f);
    summerPalm(73.0f, 25.8f, 1.0f);
    summerPalm(78.0f, 25.8f, 0.9f);
}

void summerRiver()
{
    glColor3f(0.13f, 0.55f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  22.0f);
    glVertex2f(80.0f, 22.0f);
    glVertex2f(80.0f, 26.0f);
    glVertex2f(0.0f,  26.0f);
    glEnd();

    glColor3f(0.10f, 0.45f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  22.0f);
    glVertex2f(80.0f, 22.0f);
    glVertex2f(80.0f, 23.0f);
    glVertex2f(0.0f,  23.0f);
    glEnd();

    glColor3f(0.70f, 0.88f, 1.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for(int i = 0; i < 8; i++)
    {
        float hx = i * 10.0f + summerRiverX * 3.0f;
        if(hx > 80.0f) hx -= 80.0f;
        glVertex2f(hx,        24.0f);  glVertex2f(hx + 3.0f, 24.0f);
        glVertex2f(hx + 2.0f, 25.0f);  glVertex2f(hx + 5.0f, 25.0f);
    }
    glEnd();
}

void summerForeGround()
{
    glColor3f(0.34f, 0.72f, 0.16f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  0.0f);
    glVertex2f(80.0f, 0.0f);
    glVertex2f(80.0f, 20.6f);
    glVertex2f(0.0f,  20.6f);
    glEnd();

    glColor3f(0.28f, 0.62f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  0.0f);
    glVertex2f(80.0f, 0.0f);
    glVertex2f(80.0f, 8.0f);
    glVertex2f(0.0f,  8.0f);
    glEnd();
}

void summerRoad()
{
    glColor3f(0.85f, 0.72f, 0.42f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  4.5f);
    glVertex2f(80.0f, 4.5f);
    glVertex2f(80.0f, 9.5f);
    glVertex2f(0.0f,  9.5f);
    glEnd();

    glColor3f(0.90f, 0.80f, 0.52f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,  6.4f);
    glVertex2f(80.0f, 6.4f);
    glVertex2f(80.0f, 7.6f);
    glVertex2f(0.0f,  7.6f);
    glEnd();
}

void summerFrontTree(float x, float y)
{
    glColor3f(0.36f, 0.22f, 0.09f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.7f, y);
    glVertex2f(x + 0.7f, y);
    glVertex2f(x + 0.7f, y + 5.0f);
    glVertex2f(x - 0.7f, y + 5.0f);
    glEnd();

    float sO = windOn ? sin(summerSway) * 0.5f : 0.0f;
    glColor3f(0.08f, 0.52f, 0.13f);
    drawCircle(x + sO,        y + 6.0f, 3.0f);
    drawCircle(x - 2.4f + sO, y + 5.0f, 2.4f);
    drawCircle(x + 2.4f + sO, y + 5.0f, 2.4f);
    drawCircle(x + sO,        y + 8.0f, 2.2f);
}

void summerFrontTrees()
{
    summerFrontTree(4.0f,  9.0f);
    summerFrontTree(76.0f, 9.0f);
}

void summerRoadTrees()
{
    summerTree(22.0f, 9.8f, 0.7f);
    summerTree(31.0f, 9.8f, 0.7f);
    summerTree(70.0f, 9.8f, 0.7f);
}

void summerCar(float x)
{
    float y = 5.6f;

    glColor3f(0.08f, 0.16f, 0.60f);
    glBegin(GL_QUADS);
    glVertex2f(x,        y);
    glVertex2f(x + 6.0f, y);
    glVertex2f(x + 6.0f, y + 1.8f);
    glVertex2f(x,        y + 1.8f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x + 1.2f, y + 1.8f);
    glVertex2f(x + 4.6f, y + 1.8f);
    glVertex2f(x + 3.9f, y + 3.1f);
    glVertex2f(x + 1.9f, y + 3.1f);
    glEnd();

    glColor3f(0.75f, 0.88f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(x + 1.6f, y + 2.0f);
    glVertex2f(x + 2.8f, y + 2.0f);
    glVertex2f(x + 2.5f, y + 2.9f);
    glVertex2f(x + 1.9f, y + 2.9f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 3.0f, y + 2.0f);
    glVertex2f(x + 4.3f, y + 2.0f);
    glVertex2f(x + 3.8f, y + 2.9f);
    glVertex2f(x + 3.1f, y + 2.9f);
    glEnd();

    glColor3f(0.05f, 0.05f, 0.05f);
    drawCircle(x + 1.5f, y, 0.9f);
    drawCircle(x + 4.5f, y, 0.9f);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawCircle(x + 1.5f, y, 0.4f);
    drawCircle(x + 4.5f, y, 0.4f);
}

void summerFence(float x, float y)
{
    glColor3f(0.48f, 0.30f, 0.12f);

    glBegin(GL_QUADS);
    glVertex2f(x,         y + 0.8f);
    glVertex2f(x + 12.0f, y + 0.8f);
    glVertex2f(x + 12.0f, y + 1.2f);
    glVertex2f(x,         y + 1.2f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x,         y + 1.8f);
    glVertex2f(x + 12.0f, y + 1.8f);
    glVertex2f(x + 12.0f, y + 2.2f);
    glVertex2f(x,         y + 2.2f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x,        y); glVertex2f(x + 0.5f, y);
    glVertex2f(x + 0.5f, y + 2.8f); glVertex2f(x, y + 2.8f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 4.0f, y); glVertex2f(x + 4.5f, y);
    glVertex2f(x + 4.5f, y + 2.8f); glVertex2f(x + 4.0f, y + 2.8f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 8.0f, y); glVertex2f(x + 8.5f, y);
    glVertex2f(x + 8.5f, y + 2.8f); glVertex2f(x + 8.0f, y + 2.8f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 11.5f, y); glVertex2f(x + 12.0f, y);
    glVertex2f(x + 12.0f, y + 2.8f); glVertex2f(x + 11.5f, y + 2.8f);
    glEnd();
}

void summerFences()
{
    summerFence(18.0f, 1.8f);
    summerFence(54.0f, 10.0f);
}

void summerBush(float x, float y, float s)
{
    glColor3f(0.14f, 0.50f, 0.14f);
    drawCircle(x,            y,            1.4f * s);
    drawCircle(x + 1.3f * s, y + 0.3f * s, 1.6f * s);
    drawCircle(x + 2.6f * s, y,            1.4f * s);
}

void summerBushes()
{
    summerBush(2.0f,  2.5f,  1.1f);
    summerBush(46.0f, 2.4f,  0.8f);
    summerBush(72.0f, 3.0f,  1.0f);
    summerBush(8.0f,  9.7f,  0.7f);
    summerBush(18.0f, 9.7f,  0.6f);
    summerBush(37.0f, 9.7f,  0.7f);
    summerBush(48.0f, 9.7f,  0.6f);
    summerBush(6.0f,  3.4f,  0.6f);
    summerBush(40.0f, 3.4f,  0.6f);
    summerBush(50.0f, 3.4f,  0.6f);
    summerBush(62.0f, 3.4f,  0.6f);
}

void summerGrassTuft(float x, float y)
{
    glColor3f(0.18f, 0.55f, 0.14f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x,        y); glVertex2f(x + 0.3f, y + 1.4f); glVertex2f(x + 0.6f, y);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 0.5f, y); glVertex2f(x + 0.9f, y + 1.6f); glVertex2f(x + 1.2f, y);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 1.0f, y); glVertex2f(x + 1.3f, y + 1.3f); glVertex2f(x + 1.6f, y);
    glEnd();
}

void summerFlower(float x, float y, float r, float g, float b)
{
    glColor3f(r, g, b);
    drawCircle(x - 0.4f, y,        0.4f);
    drawCircle(x + 0.4f, y,        0.4f);
    drawCircle(x,        y + 0.4f, 0.4f);
    drawCircle(x,        y - 0.4f, 0.4f);
    glColor3f(1.0f, 0.9f, 0.2f);
    drawCircle(x, y, 0.35f);
}

void summerFlowerPatch(float x, float r, float g, float b)
{
    summerGrassTuft(x - 1.6f, 0.4f);
    summerGrassTuft(x + 1.2f, 0.4f);
    summerFlower(x,        1.6f, r, g, b);
    summerFlower(x - 1.2f, 1.1f, 1.0f, 1.0f, 1.0f);
    summerFlower(x + 1.4f, 1.3f, 0.95f, 0.75f, 0.10f);
}

void summerFlowers()
{
    summerFlowerPatch(8.0f,  0.90f, 0.20f, 0.20f);
    summerFlowerPatch(18.0f, 0.85f, 0.25f, 0.70f);
    summerFlowerPatch(28.0f, 0.90f, 0.20f, 0.20f);
    summerFlowerPatch(40.0f, 0.85f, 0.25f, 0.70f);
    summerFlowerPatch(50.0f, 0.90f, 0.20f, 0.20f);
    summerFlowerPatch(60.0f, 0.85f, 0.25f, 0.70f);
    summerFlowerPatch(70.0f, 0.90f, 0.20f, 0.20f);
}

// Full summer scene body (no glClear / glutSwapBuffers - master display() handles those)
void drawSummerScene()
{
    summerSky();
    summerMountains();
    summerSun();
    summerClouds();
    summerBirds();

    summerFarGround();
    summerDistantField();
    summerDistantTrees();
    summerHouses();
    summerBackTrees();
    summerRiver();

    summerForeGround();
    summerRoad();

    drawRailway();
    drawTrain(trainX);

    summerCar(summerCarX);
    summerFences();
    summerRoadTrees();
    summerFrontTrees();
    summerBushes();
    summerFlowers();

    if(!sunBright)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.08f, 0.50f);
        glBegin(GL_QUADS);
        glVertex2f(0.0f,  0.0f);
        glVertex2f(80.0f, 0.0f);
        glVertex2f(80.0f, 45.0f);
        glVertex2f(0.0f,  45.0f);
        glEnd();
        glDisable(GL_BLEND);
    }
}


// ======================================================
// ======================================================
// MONSOON SCENE FUNCTIONS
// ======================================================
// ======================================================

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
    glColor3f(0.38f, 0.41f, 0.44f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 20.0f);
    glVertex2f(80.0f, 20.0f);
    glVertex2f(80.0, 23.0f);
    glVertex2f(0.0, 23.0f);
    glEnd();
}

void monsoonGround2()
{
    glColor3f(0.38f, 0.41f, 0.44f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 8.0f);
    glVertex2f(80.0f, 8.0f);
    glVertex2f(80.0, 17.0f);
    glVertex2f(0.0, 17.0f);
    glEnd();
}

void monsoonGround3()
{
    glColor3f(0.38f, 0.41f, 0.44f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(80.0f, 0.0f);
    glVertex2f(80.0, 3.0f);
    glVertex2f(0.0, 3.0f);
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
    glColor3f(0.65f, 0.65f, 0.65f);
    glBegin(GL_POLYGON);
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
    glColor3f(0.20f, 0.32f, 0.55f);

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

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(18.0f, 7.0f);
    glVertex2f(21.0f, 7.0f);
    glVertex2f(21.0, 9.0f);
    glVertex2f(18.0, 9.0f);
    glVertex2f(18.0f, 7.0f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(20.0f, 9.0f);
    glVertex2f(20.0f, 7.0f);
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
    glColor3f(0.65f, 0.25f, 0.25f);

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

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(45.0f, 9.0f);
    glVertex2f(47.0f, 9.0f);
    glVertex2f(47.0f, 12.4f);
    glVertex2f(45.0f, 12.4f);
    glVertex2f(45.0f, 9.0f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(48.0f, 10.0f);
    glVertex2f(50.0f, 10.0f);
    glVertex2f(50.0f, 12.0f);
    glVertex2f(48.0f, 12.0f);
    glVertex2f(48.0f, 10.0f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(51.0f, 10.0f);
    glVertex2f(53.0f, 10.0f);
    glVertex2f(53.0f, 12.0f);
    glVertex2f(51.0f, 12.0f);
    glVertex2f(51.0f, 10.0f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(54.0f, 10.0f);
    glVertex2f(56.0f, 10.0f);
    glVertex2f(56.0f, 12.0f);
    glVertex2f(54.0f, 12.0f);
    glVertex2f(54.0f, 10.0f);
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
    glColor3f(0.08f, 0.11f, 0.13f);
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
    glColor3f(0.08f, 0.11f, 0.13f);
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
    monsoonCircle(13.0f, 42.0f, 1.3f, 0.22f, 0.27f, 0.33f);
monsoonCircle(15.0f, 42.0f, 2.0f, 0.22f, 0.27f, 0.33f);
monsoonCircle(18.0f, 42.0f, 2.7f, 0.22f, 0.27f, 0.33f);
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
    monsoonGround2();
    monsoonGround3();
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
// MASTER DISPLAY  (picks the active scene)
// ======================================================

void display()
{
    if(currentScene == 0)
    {
        if(nightMode)
        glClearColor(0.04f, 0.07f, 0.16f, 1.0f);
    else
        glClearColor(0.53f, 0.81f, 0.98f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    if(nightMode)
    {
        drawMoon();
        drawStars();
    }
    else
    {
        drawSun();
        drawCloud(cloud1X, 38.0f, 1.1f);
        drawCloud(cloud2X, 39.0f, 1.3f);
        drawCloud(cloud3X, 37.0f, 1.0f);
    }

    }
    else if(currentScene == 1)
    {
        glClearColor(0.58f, 0.82f, 1.0f, 1.0f);
    }
    else if(currentScene == 2)
    {
        if(monsoonDay)
        {
            glClearColor(0.40f, 0.48f, 0.55f,1.0f);
        }
        else
        {
            glClearColor(0.12f, 0.15f, 0.20f,1.0f);
        }
    }

    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if(currentScene == 0)
        drawSpringScene();
    else if(currentScene == 1)
        drawSummerScene();
    else if(currentScene == 2)
        drawMonsoonScene();

    /*if(rainMode)
        drawRain();*/
        if(monsoonDay)
        {
            glClearColor(0.40f, 0.55f, 0.65f, 1.0f);
        }
        else
        {
            glClearColor(0.08f, 0.12f, 0.18f, 1.0f);
        }

     glutSwapBuffers();
}


// ======================================================
// ANIMATION  (shared train/smoke + summer-only extras)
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
        trainX = -55.0f;
        currentScene = (currentScene + 1) % sceneNums;   // switch scene when train finishes crossing
    }
}
        if(carMoving)
        {
            summerCarX -= 0.06f;
            if(summerCarX < -12.0f) summerCarX = 80.0f;
        }

        if(windOn) summerSway += 0.06f;

        summerCloudX += 0.015f;
        if(summerCloudX > 90.0f) summerCloudX = 0.0f;
        summerRiverX += 0.02f;
        if(summerRiverX > 30.0f) summerRiverX = 0.0f;
        summerWing   += 0.15f;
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
        if(currentScene == 0 || currentScene ==1)
        {
            animationOn = !animationOn;
        }
        monsoonThunderStart =! monsoonThunderStart;
        monsoonRainfallStart =! monsoonRainfallStart;
        monsoonTreeMove =! monsoonTreeMove;
        monsoonCloudStart =!monsoonCloudStart;
    }
    else if(key == 't' || key == 'T')
    {
        trainMoving = !trainMoving;
    }
    else if(key == 'r' || key == 'R')
    {
        //trainX = -55.0f;
        summerSmoke = 0.0f;
        //monsoonRainfallStart = !monsoonRainfallStart;
    }
    else if(key == 'n' || key == 'N')
    {
        nightMode = !nightMode;
    }
    else if(key == 'b' || key == 'B')
    {
        butterflyMoving = !butterflyMoving;
    }
    else if(key == 'p' || key == 'P')
    {
        birdsMoving = !birdsMoving;
    }
    else if(key == 'y' || key == 'Y')
    {
        rainMode = !rainMode;
    }
    else if(key == ' ')
    {
        boatMoving = !boatMoving;
        monsoonDay = !monsoonDay;
    }
    else if(key == 'c' || key == 'C')
    {
        carMoving = !carMoving;             // summer
    }
    else if(key == 'x' || key == 'X')
    {
        windOn = !windOn;
    }
    else if(key == 'l' || key == 'L')
    {
        monsoonLightStart = !monsoonLightStart;
    }
    else if(key == 'k' || key == 'K')
    {
        monsoonCloudStart = !monsoonCloudStart;
    }
    else if(key == 'z' || key == 'Z')
    {
        currentScene = (currentScene + 1) % sceneNums;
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
        if(currentScene == 0)
        {
            // Spring: reposition butterfly if click lands near the railway strip
            if(wx >= 2.0f && wx <= 78.0f && wy >= 12.0f && wy <= 17.0f)
            {
                butterfly1X = wx;
                butterflyMoving = true;
                butterflyDirection = 1;
            }
        }
        else if(currentScene == 1)
        {
            // Summer / Monsoon: click on the train to toggle it
            if(wx >= trainX - 48.0f && wx <= trainX + 18.0f &&
               wy >= 17.0f && wy <= 29.0f)
            {
                trainMoving = !trainMoving;
            }
        }
        else if(currentScene == 2)
        {
            //rain toggling
            monsoonRainfallStart = !monsoonRainfallStart;

        }
    }
    else if(button == GLUT_RIGHT_BUTTON)
    {
        if(currentScene == 0)
        {
            // Spring: right click toggles night mode
            nightMode = !nightMode;
        }
        else if(currentScene == 1)
        {
            // Summer: right click near the sun toggles its brightness
            float dx = wx - 11.0f;
            float dy = wy - 39.0f;
            if(dx*dx + dy*dy <= 36.0f) sunBright = !sunBright;
        }
        else if(currentScene == 2)
        {
            // Monsoon: right click toggles thunder
            monsoonThunderStart = !monsoonThunderStart;
        }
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
    glutCreateWindow("Rural Train Journey - Summer / Monsoon");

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
    glutTimerFunc(20, boatUpdate, 0);
    glutTimerFunc(20, butterflyUpdate, 0);
    glutTimerFunc(20, birdsUpdate, 0);
    glutTimerFunc(20, cloudUpdate, 0);
    glutTimerFunc(20, rainUpdate, 0);
    glutTimerFunc(60, monsoonRainfallUpdate,0);
    glutTimerFunc(2000, monsoonAdvertisementUpdate,0);
    glutTimerFunc(2000,monsoonTrafficLightUpdate,0);

    glutMainLoop();
    return 0;
}
