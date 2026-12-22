#include <GL/glut.h>
#include <string>

class Messages {
public:
    bool gameOver = false;
    bool showStart = true;
    int finalScore = 0;

    void drawText(float x, float y, const char* text, void* font, float R, float G, float B, bool bold = false) {
        glColor3f(R, G, B);
        glRasterPos2f(x, y);
        for (const char* c = text; *c; ++c)
            glutBitmapCharacter(font, *c);

        if (bold) {
            glRasterPos2f(x + 1, y);
            for (const char* c = text; *c; ++c)
                glutBitmapCharacter(font, *c);
        }
    }

    void drawButton(float x, float y, const char* label, float r, float g, float b) {
        float w = 200, h = 50;
        glColor4f(r, g, b, 0.8f);
        glBegin(GL_QUADS);
        glVertex2f(x - w / 2, y - h / 2);
        glVertex2f(x + w / 2, y - h / 2);
        glVertex2f(x + w / 2, y + h / 2);
        glVertex2f(x - w / 2, y + h / 2);
        glEnd();
        drawText(x - 60, y - 8, label, GLUT_BITMAP_HELVETICA_18, 1, 1, 1, true);
    }

    void drawOverlay() {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0, 0, 0, 0.45f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();
        glDisable(GL_BLEND);
    }

    void drawCard() {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.45f);
        glBegin(GL_QUADS);
        glVertex2f(220.0f, 180.0f);
        glVertex2f(555.0f, 180.0f);
        glVertex2f(555.0f, 400.0f);
        glVertex2f(220.0f, 400.0f);
        glEnd();
        glDisable(GL_BLEND);
    }

    void displayMessage(float cx, float cy) {
        drawOverlay();
        drawCard();
        if (showStart) {
            drawText(320, 360, "Floppy Bird", GLUT_BITMAP_TIMES_ROMAN_24, 0, 1, 0, true);
            drawText(280, 320, "Ready to fly? Press START!", GLUT_BITMAP_HELVETICA_18, 1, 1, 1);
            drawButton(400, 260, "START GAME", 0, 0.6f, 0);
            drawText(330, 210, "or just press SPACE", GLUT_BITMAP_HELVETICA_12, 1, 1, 1);
        }
        else if (gameOver) {
            drawText(320, 360, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24, 1, 0, 0, true);
            drawText(280, 320, "Don't give up! Try again", GLUT_BITMAP_HELVETICA_18, 1, 1, 1);
            std::string scoreStr = "Final Score: " + std::to_string(finalScore);
            drawText(320, 290, scoreStr.c_str(), GLUT_BITMAP_HELVETICA_18, 1, 1, 1);
            drawButton(400, 245, "PLAY AGAIN", 0.8f, 0, 0);
            drawText(350, 205, "or just press R", GLUT_BITMAP_HELVETICA_12, 0.9f, 0.9f, 0.9f);
        }
    }
};
