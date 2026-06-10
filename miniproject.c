#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 50
#define MAX_SHAPES 100

char canvas[ROWS][COLS];

typedef struct {
    int type;
    int x1, y1, x2, y2;
    int x3, y3;
    int active;
} Shape;

Shape shapes[MAX_SHAPES];
int shapeCount = 0;

void clearCanvas() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            canvas[i][j] = '_';
        }
    }
}

void plot(int x, int y) {
    if (x >= 0 && x < COLS && y >= 0 && y < ROWS) {
        canvas[y][x] = '*';
    }
}

void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        plot(x1, y1);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void drawRectangle(int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    for (int x = x1; x <= x2; x++) {
        plot(x, y1);
        plot(x, y2);
    }
    for (int y = y1; y <= y2; y++) {
        plot(x1, y);
        plot(x2, y);
    }
}

void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}

void drawCircle(int cx, int cy, int r) {
    int x = r;
    int y = 0;
    int err = 0;

    while (x >= y) {
        plot(cx + x, cy + y);
        plot(cx + y, cy + x);
        plot(cx - y, cy + x);
        plot(cx - x, cy + y);
        plot(cx - x, cy - y);
        plot(cx - y, cy - x);
        plot(cx + y, cy - x);
        plot(cx + x, cy - y);

        y++;
        if (err <= 0) {
            err += 2 * y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2 * x + 1;
        }
    }
}

void displayCanvas() {
    clearCanvas();

    for (int i = 0; i < shapeCount; i++) {
        if (!shapes[i].active) {
            continue;
        }

        if (shapes[i].type == 1) {
            drawLine(shapes[i].x1, shapes[i].y1, shapes[i].x2, shapes[i].y2);
        } else if (shapes[i].type == 2) {
            drawRectangle(shapes[i].x1, shapes[i].y1, shapes[i].x2, shapes[i].y2);
        } else if (shapes[i].type == 3) {
            drawTriangle(shapes[i].x1, shapes[i].y1, shapes[i].x2, shapes[i].y2, shapes[i].x3, shapes[i].y3);
        } else if (shapes[i].type == 4) {
            drawCircle(shapes[i].x1, shapes[i].y1, shapes[i].x2);
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void addShape() {
    if (shapeCount >= MAX_SHAPES) {
        printf("Canvas is full.\n");
        return;
    }

    Shape s;
    s.active = 1;

    printf("1. Line\n2. Rectangle\n3. Triangle\n4. Circle\nEnter choice: ");
    scanf("%d", &s.type);

    if (s.type == 1) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2);
    } else if (s.type == 2) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2);
    } else if (s.type == 3) {
        printf("Enter x1 y1 x2 y2 x3 y3: ");
        scanf("%d%d%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2, &s.x3, &s.y3);
    } else if (s.type == 4) {
        printf("Enter centerX centerY radius: ");
        scanf("%d%d%d", &s.x1, &s.y1, &s.x2);
    } else {
        printf("Invalid shape.\n");
        return;
    }

    shapes[shapeCount++] = s;
    printf("Shape added.\n");
}

void deleteShape() {
    int id;
    printf("Enter shape number (1 to %d): ", shapeCount);
    scanf("%d", &id);

    if (id < 1 || id > shapeCount || !shapes[id - 1].active) {
        printf("Invalid shape number.\n");
        return;
    }

    shapes[id - 1].active = 0;
    printf("Shape deleted.\n");
}

void modifyShape() {
    int id;
    printf("Enter shape number (1 to %d): ", shapeCount);
    scanf("%d", &id);

    if (id < 1 || id > shapeCount || !shapes[id - 1].active) {
        printf("Invalid shape number.\n");
        return;
    }

    Shape s;
    s.type = shapes[id - 1].type;
    s.active = 1;

    printf("Enter new details for the same shape type.\n");

    if (s.type == 1) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2);
    } else if (s.type == 2) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2);
    } else if (s.type == 3) {
        printf("Enter x1 y1 x2 y2 x3 y3: ");
        scanf("%d%d%d%d%d%d", &s.x1, &s.y1, &s.x2, &s.y2, &s.x3, &s.y3);
    } else if (s.type == 4) {
        printf("Enter centerX centerY radius: ");
        scanf("%d%d%d", &s.x1, &s.y1, &s.x2);
    }

    shapes[id - 1] = s;
    printf("Shape modified.\n");
}

int main() {
    int choice;

    clearCanvas();
    for (int i = 0; i < MAX_SHAPES; i++) {
        shapes[i].active = 0;
    }

    while (1) {
        printf("\n--- 2D Graphics Editor ---\n");
        printf("1. Add Shape\n");
        printf("2. Delete Shape\n");
        printf("3. Modify Shape\n");
        printf("4. Display Canvas\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addShape();
                break;
            case 2:
                deleteShape();
                break;
            case 3:
                modifyShape();
                break;
            case 4:
                displayCanvas();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}