#include <GL/glut.h>
#include <cmath>
#include <ctime>
#include <vector>
#include <cstdlib>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const int WIDTH = 800, HEIGHT = 600;

enum Weather { SUNNY, RAINY, CLOUDY, STORMY, SNOWY };
Weather currentWeather = SUNNY;
bool isNight = false;

class Drop
{
public:
    float x, y, speed;
    Drop(float _x = 0.0f, float _y = 0.0f, float _s = 1.0f) : x(_x), y(_y), speed(_s) {}
};

class Cloud
{
public:
    float x, y, speed;
    Cloud(float _x = 0.0f, float _y = 0.0f, float _s = 0.3f) : x(_x), y(_y), speed(_s) {}
};

class Button
{
public:
    int x, y, w, h;
    std::string label;
    Weather wth;
    Button(int _x = 0, int _y = 0, int _w = 0, int _h = 0, const std::string& _label = "", Weather _wth = SUNNY)
        : x(_x), y(_y), w(_w), h(_h), label(_label), wth(_wth) {
    }
    bool contains(int px, int py) const {
        return (px >= x && px <= x + w && py >= y && py <= y + h);
    }
};

class Tree
{
public:
    float x, y, scale;
    Tree(float _x = 0.0f, float _y = 0.0f, float _scale = 1.0f) : x(_x), y(_y), scale(_scale) {}
};

std::vector<Drop> drops;
std::vector<Cloud> clouds;
std::vector<Button> buttons;
std::vector<Tree> trees;
std::vector<std::pair<int, int>> starsPos;

bool showSnowControls = false;

void drawText(float x, float y, const std::string& s)
{
    glRasterPos2f(x, y);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawSkyGradient()
{
    glBegin(GL_QUADS);
    if (isNight) glColor3f(0.09f, 0.08f, 0.18f);
    else if (currentWeather == SUNNY) glColor3f(0.4f, 0.8f, 1.0f);
    else if (currentWeather == CLOUDY || currentWeather == RAINY) glColor3f(0.5f, 0.5f, 0.6f);
    else glColor3f(0.3f, 0.4f, 0.5f);
    glVertex2f(0, HEIGHT);
    glVertex2f(WIDTH, HEIGHT);

    if (isNight) glColor3f(0.01f, 0.01f, 0.09f);
    else if (currentWeather == SUNNY) glColor3f(0.9f, 0.9f, 1.0f);
    else glColor3f(0.4f, 0.4f, 0.5f);

    glVertex2f(WIDTH, 0);
    glVertex2f(0, 0);
    glEnd();
}

void drawSunOrMoon()
{
    float cx = 700, cy = 500, r = 40;
    if (isNight) glColor3f(1.0f, 1.0f, 0.8f);
    else glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++) {
        float a = 2.0f * M_PI * i / 100;
        glVertex2f(cx + cos(a) * r, cy + sin(a) * r);
    }
    glEnd();
}

void drawStars()
{
    if (!isNight) return;
    glColor3f(1, 1, 1);
    glPointSize(1.5f);
    glBegin(GL_POINTS);
    for (auto& p : starsPos) glVertex2f((float)p.first, (float)p.second);
    glEnd();
}

void drawClouds()
{
    if (currentWeather == SUNNY) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 0.85f);
    for (auto& c : clouds) {
        for (int k = 0; k < 4; ++k) {
            float ox = -35.0f + k * 25.0f;
            float oy = (k % 2 == 0) ? 8.0f : -6.0f;
            float rx = 40.0f + (k * 5);
            float ry = 22.0f + (k * 3);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(c.x + ox, c.y + oy);
            for (int i = 0; i <= 60; i++)
            {
                float a = 2 * M_PI * i / 60;
                glVertex2f(c.x + ox + cos(a) * rx, c.y + oy + sin(a) * ry);
            }
            glEnd();
        }
    }
    glDisable(GL_BLEND);
}

void drawRainSnow()
{
    if (currentWeather != RAINY && currentWeather != SNOWY) return;
    if (currentWeather == RAINY) {
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        glColor3f(0.7f, 0.7f, 1.0f);
        for (auto& d : drops) {
            glVertex2f(d.x, d.y);
            glVertex2f(d.x, d.y - 10);
        }
        glEnd();
    }
    else
    {
        glPointSize(3.0f);
        glBegin(GL_POINTS);
        glColor3f(0.95f, 0.95f, 1.0f);
        for (auto& d : drops) glVertex2f(d.x, d.y);
        glEnd();
    }
}

void drawVillageBackground()
{
    glColor3f(0.6f, 0.82f, 0.44f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WIDTH, 0);
    glVertex2f(WIDTH, 200);
    glVertex2f(0, 200);
    glEnd();

    glColor3f(0.4f, 0.7f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(520, 0);
    glVertex2f(600, 0);
    glVertex2f(670, 120);
    glVertex2f(570, 190);
    glEnd();

    glColor3f(0.65f, 0.55f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(220, 0);
    glVertex2f(270, 0);
    glVertex2f(330, 200);
    glVertex2f(160, 200);
    glEnd();

    glColor3f(0.22f, 0.42f, 0.18f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 200);
    glVertex2f(WIDTH, 200);
    glVertex2f(WIDTH, 320);
    glVertex2f(0, 320);
    glEnd();

    glColor3f(0.16f, 0.31f, 0.13f);
    glBegin(GL_TRIANGLES);
    glVertex2f(100, 320); glVertex2f(170, 370); glVertex2f(240, 320);
    glVertex2f(340, 320); glVertex2f(410, 360); glVertex2f(480, 320);
    glVertex2f(580, 320); glVertex2f(650, 380); glVertex2f(740, 320);
    glEnd();

    float hx[] = { 110, 200, 310, 480, 600 };
    float hy[] = { 180, 150, 170, 165, 190 };
    float colors[5][3] = {
        {0.95f,0.6f,0.32f}, {0.87f,0.45f,0.2f}, {0.74f,0.55f,0.16f}, {0.92f,0.75f,0.44f}, {0.65f,0.33f,0.24f}
    };
    for (int i = 0; i < 5; i++) {
        glColor3fv(colors[i]);
        glBegin(GL_QUADS);
        glVertex2f(hx[i], hy[i]);
        glVertex2f(hx[i] + 50, hy[i]);
        glVertex2f(hx[i] + 50, hy[i] + 32);
        glVertex2f(hx[i], hy[i] + 32);
        glEnd();

        glColor3f(0.5f, 0.09f, 0.09f);
        glBegin(GL_TRIANGLES);
        glVertex2f(hx[i] - 7, hy[i] + 32);
        glVertex2f(hx[i] + 25, hy[i] + 55);
        glVertex2f(hx[i] + 57, hy[i] + 32);
        glEnd();

        glColor3f(0.35f, 0.22f, 0.12f);
        glBegin(GL_QUADS);
        glVertex2f(hx[i] + 20, hy[i]);
        glVertex2f(hx[i] + 30, hy[i]);
        glVertex2f(hx[i] + 30, hy[i] + 18);
        glVertex2f(hx[i] + 20, hy[i] + 18);
        glEnd();
    }

    for (auto& t : trees)
    {
        float tx = t.x, ty = t.y, scale = t.scale;
        glColor3f(0.32f, 0.17f, 0.05f);
        glBegin(GL_QUADS);
        glVertex2f(tx, ty);
        glVertex2f(tx + 8 * scale, ty);
        glVertex2f(tx + 8 * scale, ty + 22 * scale);
        glVertex2f(tx, ty + 22 * scale);
        glEnd();

        glColor3f(0.13f, 0.6f, 0.13f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(tx + 4 * scale, ty + 30 * scale);
        for (int j = 0; j <= 20; ++j) {
            float a = 2 * M_PI * j / 20;
            glVertex2f(tx + 4 * scale + cos(a) * 16 * scale, ty + 22 * scale + sin(a) * 15 * scale);
        }
        glEnd();
    }

    glColor3f(1, 1, 1);
    for (int i = 0;i < 10;i++)
    {
        float fx = 60 + (i * 60);
        glBegin(GL_LINES);
        glVertex2f(fx, 203); glVertex2f(fx, 210);
        glEnd();
        glBegin(GL_LINES);
        glVertex2f(fx, 206); glVertex2f(fx + 40, 206);
        glEnd();
    }
}

void drawButtons()
{
    for (auto& b : buttons)
    {
        glColor3f(0.8f, 0.8f, 0.8f);
        glBegin(GL_QUADS);
        glVertex2f(b.x, b.y);
        glVertex2f(b.x + b.w, b.y);
        glVertex2f(b.x + b.w, b.y + b.h);
        glVertex2f(b.x, b.y + b.h);
        glEnd();
        glColor3f(0, 0, 0);
        drawText(b.x + 8, b.y + 8, b.label);
    }

    if (showSnowControls)
    {
        glColor3f(0.7f, 0.9f, 1.0f);
        glBegin(GL_QUADS);
        glVertex2f(470, 10); glVertex2f(550, 10);
        glVertex2f(550, 40); glVertex2f(470, 40);
        glEnd();
        glColor3f(0, 0, 0);
        drawText(480, 18, "More Snow");

        glColor3f(0.9f, 0.8f, 0.8f);
        glBegin(GL_QUADS);
        glVertex2f(560, 10); glVertex2f(640, 10);
        glVertex2f(640, 40); glVertex2f(560, 40);
        glEnd();
        glColor3f(0, 0, 0);
        drawText(570, 18, "Less Snow");
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawSkyGradient();
    drawVillageBackground();
    drawStars();
    drawSunOrMoon();
    drawClouds();
    drawRainSnow();
    drawButtons();
    glutSwapBuffers();
}

void update(int)
{
    for (auto& d : drops)
    {
        d.y -= d.speed;
        if (d.y < 0) {
            d.y = HEIGHT;
            d.x = float(rand() % WIDTH);
        }
    }

    for (auto& c : clouds)
    {
        c.x += c.speed;
        if (c.x > WIDTH + 100) c.x = -120.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(33, update, 0);
}

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        int winW = glutGet(GLUT_WINDOW_WIDTH);
        int winH = glutGet(GLUT_WINDOW_HEIGHT);

        float scaleX = (float)WIDTH / winW;
        float scaleY = (float)HEIGHT / winH;

        x = int(x * scaleX);
        y = int((winH - y) * scaleY);

        for (auto& b : buttons)
        {
            if (b.contains(x, y))
            {
                currentWeather = b.wth;

                if (currentWeather == RAINY || currentWeather == SNOWY)
                {
                    for (auto& d : drops) {
                        d.x = float(rand() % WIDTH);
                        d.y = float(rand() % HEIGHT);
                        d.speed = float(3 + rand() % 3);
                    }
                }

                if (currentWeather == SNOWY) showSnowControls = true;
                else showSnowControls = false;
            }
        }

        if (showSnowControls) {
            if (x >= 470 && x <= 550 && y >= 10 && y <= 40)
            {
                for (int i = 0; i < 50; i++)
                {
                    drops.push_back({ float(rand() % WIDTH), float(rand() % HEIGHT), float(2 + rand() % 3) });
                }
            }
            if (x >= 560 && x <= 640 && y >= 10 && y <= 40)
            {
                if (drops.size() > 50) drops.resize(drops.size() - 50);
            }
        }

    }
}

void keyboard(unsigned char key, int, int)
{
    if (key == 'd' || key == 'D') isNight = !isNight;
    if (key == 27) exit(0);
}

void initScene()
{
    srand((unsigned)time(0));
    drops.clear();
    clouds.clear();
    trees.clear();
    starsPos.clear();

    for (int i = 0; i < 170; i++)
        drops.emplace_back(float(rand() % WIDTH), float(rand() % HEIGHT), float(3 + rand() % 3));

    for (int i = 0; i < 8; i++)
        clouds.emplace_back(float(rand() % WIDTH), 420.0f + float(rand() % 80), 0.3f + (rand() % 10) / 100.0f);

    for (int i = 0; i < 10; ++i)
    {
        float tx = 60 + float(rand() % 680);
        float ty = 200 + float(rand() % 80);
        float scale = 1.0f + (rand() % 30) / 40.0f;
        trees.emplace_back(tx, ty, scale);
    }

    for (int i = 0; i < 120; ++i)
    {
        int sx = rand() % WIDTH;
        int sy = 300 + rand() % (HEIGHT - 300);
        starsPos.emplace_back(sx, sy);
    }

    buttons =
    {
        Button(10, 10, 80, 30, "Sunny", SUNNY),
        Button(100, 10, 80, 30, "Rainy", RAINY),
        Button(190, 10, 80, 30, "Cloudy", CLOUDY),
        Button(280, 10, 80, 30, "Snowy", SNOWY),
        Button(370, 10, 80, 30, "Stormy", STORMY)
    };
}

void setup()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
    initScene();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(33, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("🌦️ Realistic Weather Simulation: OpenGL Village");

    glutFullScreen();

    setup();
    glutMainLoop();
    return 0;
}
