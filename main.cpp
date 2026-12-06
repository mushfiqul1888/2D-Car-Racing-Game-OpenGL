#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

// =============================================================
//                      CAR RACING GAME
// =============================================================

// Screen Constants
#define WIN_W 1366
#define WIN_H 768
#define ROAD_W 480.0f
#define ROAD_X ((WIN_W - ROAD_W) / 2.0f)
#define LANE_W (ROAD_W / 3.0f)
#define MAX_ENEMIES 4

// Game States
#define STATE_MENU 0
#define STATE_PLAYING 1
#define STATE_PAUSED 2
#define STATE_GAMEOVER 3

// Enemy Car Structure
typedef struct {
    float x, y;
    float speed;
    bool active;
    int type; // 0: Red, 1: Yellow, 2: Purple, 3: Cyan
} EnemyCar;

// Global Game Variables
int gameState = STATE_MENU;
float playerX = 0.0f;
float playerY = 120.0f;
int playerLane = 1;

EnemyCar enemies[MAX_ENEMIES];

int score = 0;
int health = 3;
int fuel = 100;
float gameSpeed = 6.0f;
float scrollY = 0.0f;
float distanceKm = 0.0f;

int frameCounter = 0;
int spawnTimer = 0;
bool isNight = false;

// Collision Effects
int invincibleTimer = 0;  // Blinking timer after collision
float bumpShakeX = 0.0f;  // Side recoil shake on hit

// -------------------- 1. Helper Drawing Functions --------------------

void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawCircle(float cx, float cy, float r, float red, float green, float blue) {
    glColor3f(red, green, blue);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 30; i++) {
        float angle = 2.0f * 3.14159f * i / 30;
        glVertex2f(cx + cosf(angle) * r, cy + sinf(angle) * r);
    }
    glEnd();
}

void drawText(float x, float y, char* text) {
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// -------------------- 2. Environment Scenery --------------------

void drawBuilding(float x, float y, float w, float h, float r, float g, float b, char* name) {
    float bright = isNight ? 0.3f : 1.0f;

    drawRect(x, y, w, h, r * bright, g * bright, b * bright);
    drawRect(x, y + h, w, 10, r * 0.7f * bright, g * 0.7f * bright, b * 0.7f * bright);

    for (int f = 0; f < 4; f++) {
        for (int wIdx = 0; wIdx < 3; wIdx++) {
            float wx = x + 8 + wIdx * (w / 4);
            float wy = y + 15 + f * (h / 5);
            if (isNight && (f + wIdx) % 2 == 0) {
                drawRect(wx, wy, 12, 15, 1.0f, 0.9f, 0.3f);
            } else {
                drawRect(wx, wy, 12, 15, 0.4f, 0.7f, 0.9f);
            }
        }
    }

    drawRect(x + 5, y + h - 20, w - 10, 15, 0.2f, 0.2f, 0.2f);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(x + 8, y + h - 17, name);
}

void drawCitySide(bool isRight) {
    float tileH = 400.0f;
    float offset = fmodf(scrollY, tileH) - tileH;

    for (float y = offset; y < WIN_H + tileH; y += tileH) {
        float xBase = isRight ? (WIN_W - 350) : 10;

        drawRect(xBase, y, 340, 15, 0.6f, 0.6f, 0.6f);

        if (!isRight) {
            drawBuilding(xBase + 10, y + 50, 80, 150, 0.2f, 0.4f, 0.7f, "HOTEL");
            drawBuilding(xBase + 100, y + 50, 90, 130, 0.7f, 0.7f, 0.7f, "HOSP");
            drawBuilding(xBase + 200, y + 50, 75, 100, 0.8f, 0.3f, 0.2f, "SHOP");

            drawRect(xBase + 290, y + 15, 6, 20, 0.4f, 0.2f, 0.1f);
            drawCircle(xBase + 293, y + 40, 15, isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.6f, isNight ? 0.1f : 0.2f);
        } else {
            drawBuilding(xBase + 250, y + 50, 80, 150, 0.2f, 0.4f, 0.7f, "HOTEL");
            drawBuilding(xBase + 150, y + 50, 90, 130, 0.7f, 0.7f, 0.7f, "HOSP");
            drawBuilding(xBase + 65, y + 50, 75, 100, 0.8f, 0.3f, 0.2f, "SHOP");

            drawRect(xBase + 40, y + 15, 6, 20, 0.4f, 0.2f, 0.1f);
            drawCircle(xBase + 43, y + 40, 15, isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.6f, isNight ? 0.1f : 0.2f);
        }
    }
}

void drawBackground() {
    if (isNight) {
        drawRect(0, 0, WIN_W, WIN_H, 0.03f, 0.03f, 0.10f);
        drawCircle(WIN_W - 100, WIN_H - 80, 25, 0.9f, 0.9f, 0.8f);
    } else {
        drawRect(0, 0, WIN_W, WIN_H, 0.4f, 0.7f, 1.0f);
        drawCircle(WIN_W - 100, WIN_H - 80, 25, 1.0f, 0.9f, 0.0f);
    }

    drawRect(0, 0, ROAD_X, WIN_H, isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.5f, isNight ? 0.1f : 0.2f);
    drawRect(ROAD_X + ROAD_W, 0, WIN_W - (ROAD_X + ROAD_W), WIN_H, isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.5f, isNight ? 0.1f : 0.2f);

    drawCitySide(false);
    drawCitySide(true);
}

// -------------------- 3. Road & Vehicle Rendering --------------------

void drawRoad() {
    drawRect(ROAD_X, 0, ROAD_W, WIN_H, isNight ? 0.08f : 0.15f, isNight ? 0.08f : 0.15f, isNight ? 0.08f : 0.15f);

    drawRect(ROAD_X - 10, 0, 10, WIN_H, 0.9f, 0.2f, 0.2f);
    drawRect(ROAD_X + ROAD_W, 0, 10, WIN_H, 0.9f, 0.2f, 0.2f);

    float stripeOffset = fmodf(scrollY * 2.0f, 100.0f) - 100.0f;
    for (int lane = 1; lane <= 2; lane++) {
        float x = ROAD_X + lane * LANE_W;
        for (float y = stripeOffset; y < WIN_H + 100; y += 100) {
            drawRect(x - 3, y, 6, 40, 1.0f, 0.9f, 0.1f);
        }
    }
}

void drawHeadlightBeam(float x, float y) {
    if (!isNight) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(1.0f, 1.0f, 0.7f, 0.25f);

    glBegin(GL_TRIANGLES);
    glVertex2f(x - 25, y + 130);
    glVertex2f(x - 65, y + 350);
    glVertex2f(x + 5,  y + 350);

    glVertex2f(x + 25, y + 130);
    glVertex2f(x - 5,  y + 350);
    glVertex2f(x + 65, y + 350);
    glEnd();

    glDisable(GL_BLEND);
}

void drawCar(float x, float y, float r, float g, float b, bool isPlayer) {
    // Rapid Blinking animation when player is recovering from a hit
    if (isPlayer && invincibleTimer > 0) {
        if ((invincibleTimer / 4) % 2 == 0) {
            return; // Hide car in alternating frames for smooth video-like blink
        }
    }

    drawHeadlightBeam(x, y);

    // Car Body
    drawRect(x - 40, y, 80, 140, r, g, b);

    // Windows
    drawRect(x - 30, y + 40, 60, 50, 0.15f, 0.15f, 0.2f);

    float lightBright = isNight ? 1.0f : 0.8f;

    // Front Headlights
    drawRect(x - 32, y + 125, 15, 8, lightBright, lightBright, isNight ? 0.4f : 0.8f);
    drawRect(x + 17, y + 125, 15, 8, lightBright, lightBright, isNight ? 0.4f : 0.8f);

    // Back Taillights
    drawRect(x - 32, y + 5, 15, 6, 0.8f, 0.1f, 0.1f);
    drawRect(x + 17, y + 5, 15, 6, 0.8f, 0.1f, 0.1f);
}

// -------------------- 4. HUD & Menu --------------------

void drawHUD() {
    drawRect(10, WIN_H - 90, 260, 80, 0.0f, 0.0f, 0.0f);

    drawRect(20, WIN_H - 30, fuel * 2.0f, 10, 0.1f, 0.8f, 0.1f);

    char info[64];
    sprintf(info, "Score: %d | Km: %.2f", score, distanceKm);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(20, WIN_H - 55, info);

    sprintf(info, "Health: %d | Mode: %s", health, isNight ? "NIGHT" : "DAY");
    drawText(20, WIN_H - 75, info);
}

void drawMenu() {
    drawRect(0, 0, WIN_W, WIN_H, 0.08f, 0.08f, 0.12f);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(WIN_W / 2 - 140, 480, "CAR RACING GAME");

    glColor3f(0.8f, 0.9f, 0.4f);
    drawText(WIN_W / 2 - 130, 380, "Press ENTER to Start");
    drawText(WIN_W / 2 - 180, 320, "Left / Right Arrow : Switch Lane");
    drawText(WIN_W / 2 - 180, 280, "Up / Down Arrow : Speed Control");
    drawText(WIN_W / 2 - 180, 240, "N : Toggle Day/Night Mode");
    drawText(WIN_W / 2 - 180, 200, "P : Pause | R : Reset | ESC : Exit");
}

// -------------------- 5. Game Logic & Collision --------------------

void spawnEnemy() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            int lane = rand() % 3;
            enemies[i].x = ROAD_X + lane * LANE_W + LANE_W / 2;
            enemies[i].y = WIN_H + 100;
            enemies[i].speed = gameSpeed + 1.0f + (rand() % 3);
            enemies[i].type = rand() % 4; // Color variants matching the video
            enemies[i].active = true;
            break;
        }
    }
}

void resetGame() {
    playerLane = 1;
    playerX = ROAD_X + playerLane * LANE_W + LANE_W / 2;
    invincibleTimer = 0;
    bumpShakeX = 0.0f;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].active = false;
    }

    score = 0;
    health = 3;
    fuel = 100;
    gameSpeed = 6.0f;
    distanceKm = 0.0f;
    scrollY = 0.0f;
    gameState = STATE_MENU;
}

void updateGame() {
    if (gameState != STATE_PLAYING) return;

    // Smooth Movement to Target Lane
    float targetX = ROAD_X + playerLane * LANE_W + LANE_W / 2;
    playerX += (targetX - playerX) * 0.2f;

    // Gradually decay collision side shake
    bumpShakeX *= 0.8f;

    scrollY -= gameSpeed;
    distanceKm += gameSpeed * 0.0003f;

    frameCounter++;
    if (frameCounter % 5 == 0) score += 1;
    if (frameCounter % 100 == 0 && fuel > 0) fuel -= 1;

    // Invincibility Timer decrease
    if (invincibleTimer > 0) {
        invincibleTimer--;
    }

    spawnTimer++;
    if (spawnTimer > 45) {
        spawnEnemy();
        spawnTimer = 0;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].active) {
            enemies[i].y -= enemies[i].speed;

            if (enemies[i].y < -150) {
                enemies[i].active = false;
                score += 10;
            }

            // Collision Check with Video-style Side Bounce & Blink
            if (invincibleTimer == 0 && abs((int)(playerX - enemies[i].x)) < 55 && abs((int)(playerY - enemies[i].y)) < 110) {
                health--;

                // Trigger Blinking Signal for ~1.5 seconds (60 frames)
                invincibleTimer = 60;

                // Side recoil bump away from collided car
                if (playerX < enemies[i].x) {
                    bumpShakeX = -35.0f;
                    if (playerLane > 0) playerLane--; // Knock back to left lane if available
                } else {
                    bumpShakeX = 35.0f;
                    if (playerLane < 2) playerLane++; // Knock back to right lane if available
                }

                if (health <= 0) gameState = STATE_GAMEOVER;
            }
        }
    }

    if (fuel <= 0) gameState = STATE_GAMEOVER;
}

// -------------------- 6. GLUT Callbacks & Main --------------------

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameState == STATE_MENU) {
        drawMenu();
    }
    else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
        drawBackground();
        drawRoad();

        // Enemy Cars
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].active) {
                float r = 0.9f, g = 0.2f, b = 0.2f;
                if (enemies[i].type == 1) { r = 0.9f; g = 0.8f; b = 0.1f; } // Yellow
                else if (enemies[i].type == 2) { r = 0.6f; g = 0.2f; b = 0.7f; } // Purple
                else if (enemies[i].type == 3) { r = 0.1f; g = 0.8f; b = 0.8f; } // Cyan

                drawCar(enemies[i].x, enemies[i].y, r, g, b, false);
            }
        }

        // Player Blue Car (with recoil shake offset)
        drawCar(playerX + bumpShakeX, playerY, 0.2f, 0.4f, 0.9f, true);

        drawHUD();

        if (gameState == STATE_PAUSED) {
            drawRect(0, 0, WIN_W, WIN_H, 0.0f, 0.0f, 0.0f);
            glColor3f(1.0f, 1.0f, 1.0f);
            drawText(WIN_W / 2 - 100, WIN_H / 2, "PAUSED - Press P");
        }
    }
    else if (gameState == STATE_GAMEOVER) {
        drawRect(0, 0, WIN_W, WIN_H, 0.1f, 0.0f, 0.0f);
        glColor3f(1.0f, 0.2f, 0.2f);
        drawText(WIN_W / 2 - 60, WIN_H / 2 + 20, "GAME OVER");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(WIN_W / 2 - 90, WIN_H / 2 - 20, "Press R to Restart");
    }

    glutSwapBuffers();
}

void timer(int val) {
    updateGame();
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 13 && gameState == STATE_MENU) gameState = STATE_PLAYING;
    if (key == 'p' || key == 'P') {
        if (gameState == STATE_PLAYING) gameState = STATE_PAUSED;
        else if (gameState == STATE_PAUSED) gameState = STATE_PLAYING;
    }
    if (key == 'n' || key == 'N') isNight = !isNight;
    if (key == 'r' || key == 'R') resetGame();
    if (key == 27) exit(0);
}

void specialKeys(int key, int x, int y) {
    if (gameState != STATE_PLAYING) return;

    if (key == GLUT_KEY_LEFT && playerLane > 0) playerLane--;
    if (key == GLUT_KEY_RIGHT && playerLane < 2) playerLane++;
    if (key == GLUT_KEY_UP && gameSpeed < 12.0f) gameSpeed += 0.5f;
    if (key == GLUT_KEY_DOWN && gameSpeed > 4.0f) gameSpeed -= 0.5f;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Car Racing Game (Video Match Collision)");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);

    srand((unsigned)time(NULL));
    resetGame();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
