#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 60
#define HEIGHT 20
#define MAX_SHAPES 100

#define MY_ABS(x) ((x) < 0 ? -(x) : (x))

typedef enum {
  SHAPE_LINE,
  SHAPE_RECTANGLE,
  SHAPE_CIRCLE,
  SHAPE_TRIANGLE
} ShapeType;

typedef struct {
  int x1, y1, x2, y2;
} LineData;

typedef struct {
  int x, y, w, h;
} RectData;

typedef struct {
  int cx, cy, r;
} CircleData;

typedef struct {
  int x1, y1, x2, y2, x3, y3;
} TriangleData;

typedef struct {
  int id;
  ShapeType type;
  int active;
  union {
    LineData line;
    RectData rect;
    CircleData circle;
    TriangleData triangle;
  } data;
} Shape;

/* Global array to store shapes and a canvas buffer */
Shape shapes[MAX_SHAPES];
int shape_count = 0;
int next_id = 1;
char canvas[HEIGHT][WIDTH];

/* Clear the canvas buffer with '_' */
void clear_canvas() {
  int y, x;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      canvas[y][x] = '_';
    }
  }
}

/* Display the canvas in the terminal */
void display_canvas() {
  int y, x;
  printf("\n+");
  for (x = 0; x < WIDTH; x++) {
    printf("-");
  }
  printf("+\n");

  for (y = 0; y < HEIGHT; y++) {
    printf("|");
    for (x = 0; x < WIDTH; x++) {
      putchar(canvas[y][x]);
    }
    printf("|\n");
  }

  printf("+");
  for (x = 0; x < WIDTH; x++) {
    printf("-");
  }
  printf("+\n\n");
}

/* Low-level drawing algorithms */
void draw_line(int x1, int y1, int x2, int y2) {
  int dx = MY_ABS(x2 - x1);
  int sx = x1 < x2 ? 1 : -1;
  int dy = -MY_ABS(y2 - y1);
  int sy = y1 < y2 ? 1 : -1;
  int err = dx + dy;
  int e2;

  while (1) {
    if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
      canvas[y1][x1] = '*';
    }
    if (x1 == x2 && y1 == y2)
      break;
    e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x1 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y1 += sy;
    }
  }
}

void draw_rectangle(int x, int y, int w, int h) {
  if (w <= 0 || h <= 0)
    return;
  draw_line(x, y, x + w - 1, y);
  draw_line(x, y + h - 1, x + w - 1, y + h - 1);
  draw_line(x, y, x, y + h - 1);
  draw_line(x + w - 1, y, x + w - 1, y + h - 1);
}

void draw_circle(int cx, int cy, int r) {
  int x, y, p, i;
  if (r < 0)
    return;
  x = r;
  y = 0;
  p = 1 - r;

  while (x >= y) {
    int points[8][2];
    points[0][0] = cx + x;
    points[0][1] = cy + y;
    points[1][0] = cx + y;
    points[1][1] = cy + x;
    points[2][0] = cx - y;
    points[2][1] = cy + x;
    points[3][0] = cx - x;
    points[3][1] = cy + y;
    points[4][0] = cx - x;
    points[4][1] = cy - y;
    points[5][0] = cx - y;
    points[5][1] = cy - x;
    points[6][0] = cx + y;
    points[6][1] = cy - x;
    points[7][0] = cx + x;
    points[7][1] = cy - y;

    for (i = 0; i < 8; i++) {
      int px = points[i][0];
      int py = points[i][1];
      if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
        canvas[py][px] = '*';
      }
    }

    y++;
    if (p < 0) {
      p += 2 * y + 1;
    } else {
      x--;
      p += 2 * (y - x) + 1;
    }
  }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
  draw_line(x1, y1, x2, y2);
  draw_line(x2, y2, x3, y3);
  draw_line(x3, y3, x1, y1);
}

/* Render all active shapes from the vector list onto the canvas */
void render_canvas() {
  int i;
  clear_canvas();
  for (i = 0; i < shape_count; i++) {
    if (!shapes[i].active)
      continue;

    switch (shapes[i].type) {
    case SHAPE_LINE:
      draw_line(shapes[i].data.line.x1, shapes[i].data.line.y1,
                shapes[i].data.line.x2, shapes[i].data.line.y2);
      break;
    case SHAPE_RECTANGLE:
      draw_rectangle(shapes[i].data.rect.x, shapes[i].data.rect.y,
                     shapes[i].data.rect.w, shapes[i].data.rect.h);
      break;
    case SHAPE_CIRCLE:
      draw_circle(shapes[i].data.circle.cx, shapes[i].data.circle.cy,
                  shapes[i].data.circle.r);
      break;
    case SHAPE_TRIANGLE:
      draw_triangle(shapes[i].data.triangle.x1, shapes[i].data.triangle.y1,
                    shapes[i].data.triangle.x2, shapes[i].data.triangle.y2,
                    shapes[i].data.triangle.x3, shapes[i].data.triangle.y3);
      break;
    }
  }
}

/* Add shape functions */
int add_line(int x1, int y1, int x2, int y2) {
  Shape s;
  if (shape_count >= MAX_SHAPES)
    return -1;
  s.id = next_id++;
  s.type = SHAPE_LINE;
  s.active = 1;
  s.data.line.x1 = x1;
  s.data.line.y1 = y1;
  s.data.line.x2 = x2;
  s.data.line.y2 = y2;
  shapes[shape_count++] = s;
  return s.id;
}

int add_rectangle(int x, int y, int w, int h) {
  Shape s;
  if (shape_count >= MAX_SHAPES)
    return -1;
  s.id = next_id++;
  s.type = SHAPE_RECTANGLE;
  s.active = 1;
  s.data.rect.x = x;
  s.data.rect.y = y;
  s.data.rect.w = w;
  s.data.rect.h = h;
  shapes[shape_count++] = s;
  return s.id;
}

int add_circle(int cx, int cy, int r) {
  Shape s;
  if (shape_count >= MAX_SHAPES)
    return -1;
  s.id = next_id++;
  s.type = SHAPE_CIRCLE;
  s.active = 1;
  s.data.circle.cx = cx;
  s.data.circle.cy = cy;
  s.data.circle.r = r;
  shapes[shape_count++] = s;
  return s.id;
}

int add_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
  Shape s;
  if (shape_count >= MAX_SHAPES)
    return -1;
  s.id = next_id++;
  s.type = SHAPE_TRIANGLE;
  s.active = 1;
  s.data.triangle.x1 = x1;
  s.data.triangle.y1 = y1;
  s.data.triangle.x2 = x2;
  s.data.triangle.y2 = y2;
  s.data.triangle.x3 = x3;
  s.data.triangle.y3 = y3;
  shapes[shape_count++] = s;
  return s.id;
}

/* Delete shape function by ID */
int delete_shape(int id) {
  int i;
  for (i = 0; i < shape_count; i++) {
    if (shapes[i].id == id && shapes[i].active) {
      shapes[i].active = 0;
      return 1; /* Success */
    }
  }
  return 0; /* Not found */
}

/* Modify shape function by ID */
int modify_shape(int id, int p1, int p2, int p3, int p4, int p5, int p6) {
  int i;
  for (i = 0; i < shape_count; i++) {
    if (shapes[i].id == id && shapes[i].active) {
      switch (shapes[i].type) {
      case SHAPE_LINE:
        shapes[i].data.line.x1 = p1;
        shapes[i].data.line.y1 = p2;
        shapes[i].data.line.x2 = p3;
        shapes[i].data.line.y2 = p4;
        return 1;
      case SHAPE_RECTANGLE:
        shapes[i].data.rect.x = p1;
        shapes[i].data.rect.y = p2;
        shapes[i].data.rect.w = p3;
        shapes[i].data.rect.h = p4;
        return 1;
      case SHAPE_CIRCLE:
        shapes[i].data.circle.cx = p1;
        shapes[i].data.circle.cy = p2;
        shapes[i].data.circle.r = p3;
        return 1;
      case SHAPE_TRIANGLE:
        shapes[i].data.triangle.x1 = p1;
        shapes[i].data.triangle.y1 = p2;
        shapes[i].data.triangle.x2 = p3;
        shapes[i].data.triangle.y2 = p4;
        shapes[i].data.triangle.x3 = p5;
        shapes[i].data.triangle.y3 = p6;
        return 1;
      }
    }
  }
  return 0;
}

void list_shapes() {
  int i;
  int found = 0;
  printf("\n--- Active Shapes ---\n");
  for (i = 0; i < shape_count; i++) {
    if (!shapes[i].active)
      continue;
    found = 1;
    printf("ID %2d: ", shapes[i].id);
    switch (shapes[i].type) {
    case SHAPE_LINE:
      printf("Line from (%d, %d) to (%d, %d)\n", shapes[i].data.line.x1,
             shapes[i].data.line.y1, shapes[i].data.line.x2,
             shapes[i].data.line.y2);
      break;
    case SHAPE_RECTANGLE:
      printf("Rectangle at (%d, %d), width=%d, height=%d\n",
             shapes[i].data.rect.x, shapes[i].data.rect.y,
             shapes[i].data.rect.w, shapes[i].data.rect.h);
      break;
    case SHAPE_CIRCLE:
      printf("Circle at (%d, %d), radius=%d\n", shapes[i].data.circle.cx,
             shapes[i].data.circle.cy, shapes[i].data.circle.r);
      break;
    case SHAPE_TRIANGLE:
      printf("Triangle vertices: (%d, %d), (%d, %d), (%d, %d)\n",
             shapes[i].data.triangle.x1, shapes[i].data.triangle.y1,
             shapes[i].data.triangle.x2, shapes[i].data.triangle.y2,
             shapes[i].data.triangle.x3, shapes[i].data.triangle.y3);
      break;
    }
  }
  if (!found) {
    printf("No active shapes on the canvas.\n");
  }
  printf("---------------------\n\n");
}

int main() {
  char line_buf[256];
  printf("=== Interactive 2D Graphics Editor (Vector CLI Shell) ===\n");
  printf("Type 'help' to see list of commands.\n\n");

  /* Default Shapes */
  add_rectangle(5, 2, 10, 5);
  add_circle(30, 8, 4);

  while (1) {
    char cmd[32];
    char shape_type[32];
    int id, x1, y1, x2, y2, x3, y3, w, h, r;

    printf("vector> ");
    if (fgets(line_buf, sizeof(line_buf), stdin) == NULL) {
      break;
    }

    if (sscanf(line_buf, "%31s", cmd) != 1) {
      continue;
    }

    if (strcmp(cmd, "exit") == 0) {
      printf("Exiting. Goodbye!\n");
      break;
    } else if (strcmp(cmd, "show") == 0) {
      render_canvas();
      display_canvas();
    } else if (strcmp(cmd, "list") == 0) {
      list_shapes();
    } else if (strcmp(cmd, "delete") == 0) {
      if (sscanf(line_buf, "%*s %d", &id) == 1) {
        if (delete_shape(id)) {
          printf("Shape ID %d deleted.\n", id);
        } else {
          printf("Shape ID %d not found or inactive.\n", id);
        }
      } else {
        printf("Usage: delete <id>\n");
      }
    } else if (strcmp(cmd, "add") == 0) {
      if (sscanf(line_buf, "%*s %31s", shape_type) == 1) {
        if (strcmp(shape_type, "line") == 0) {
          if (sscanf(line_buf, "%*s %*s %d %d %d %d", &x1, &y1, &x2, &y2) ==
              4) {
            int nid = add_line(x1, y1, x2, y2);
            printf("Line added with ID: %d\n", nid);
          } else {
            printf("Usage: add line <x1> <y1> <x2> <y2>\n");
          }
        } else if (strcmp(shape_type, "rect") == 0) {
          if (sscanf(line_buf, "%*s %*s %d %d %d %d", &x1, &y1, &w, &h) == 4) {
            int nid = add_rectangle(x1, y1, w, h);
            printf("Rectangle added with ID: %d\n", nid);
          } else {
            printf("Usage: add rect <x> <y> <w> <h>\n");
          }
        } else if (strcmp(shape_type, "circle") == 0) {
          if (sscanf(line_buf, "%*s %*s %d %d %d", &x1, &y1, &r) == 3) {
            int nid = add_circle(x1, y1, r);
            printf("Circle added with ID: %d\n", nid);
          } else {
            printf("Usage: add circle <cx> <cy> <r>\n");
          }
        } else if (strcmp(shape_type, "tri") == 0) {
          if (sscanf(line_buf, "%*s %*s %d %d %d %d %d %d", &x1, &y1, &x2, &y2,
                     &x3, &y3) == 6) {
            int nid = add_triangle(x1, y1, x2, y2, x3, y3);
            printf("Triangle added with ID: %d\n", nid);
          } else {
            printf("Usage: add tri <x1> <y1> <x2> <y2> <x3> <y3>\n");
          }
        } else {
          printf("Unknown shape type. Options: line, rect, circle, tri\n");
        }
      } else {
        printf("Usage: add <line/rect/circle/tri> ...\n");
      }
    } else if (strcmp(cmd, "modify") == 0) {
      if (sscanf(line_buf, "%*s %d", &id) == 1) {
        int found_idx = -1;
        int i;
        for (i = 0; i < shape_count; i++) {
          if (shapes[i].id == id && shapes[i].active) {
            found_idx = i;
            break;
          }
        }
        if (found_idx != -1) {
          ShapeType stype = shapes[found_idx].type;
          if (stype == SHAPE_LINE) {
            if (sscanf(line_buf, "%*s %*d %d %d %d %d", &x1, &y1, &x2, &y2) ==
                4) {
              modify_shape(id, x1, y1, x2, y2, 0, 0);
              printf("Line ID %d modified.\n", id);
            } else {
              printf("Usage: modify <id> <x1> <y1> <x2> <y2>\n");
            }
          } else if (stype == SHAPE_RECTANGLE) {
            if (sscanf(line_buf, "%*s %*d %d %d %d %d", &x1, &y1, &w, &h) ==
                4) {
              modify_shape(id, x1, y1, w, h, 0, 0);
              printf("Rectangle ID %d modified.\n", id);
            } else {
              printf("Usage: modify <id> <x> <y> <w> <h>\n");
            }
          } else if (stype == SHAPE_CIRCLE) {
            if (sscanf(line_buf, "%*s %*d %d %d %d", &x1, &y1, &r) == 3) {
              modify_shape(id, x1, y1, r, 0, 0, 0);
              printf("Circle ID %d modified.\n", id);
            } else {
              printf("Usage: modify <id> <cx> <cy> <r>\n");
            }
          } else if (stype == SHAPE_TRIANGLE) {
            if (sscanf(line_buf, "%*s %*d %d %d %d %d %d %d", &x1, &y1, &x2,
                       &y2, &x3, &y3) == 6) {
              modify_shape(id, x1, y1, x2, y2, x3, y3);
              printf("Triangle ID %d modified.\n", id);
            } else {
              printf("Usage: modify <id> <x1> <y1> <x2> <y2> <x3> <y3>\n");
            }
          }
        } else {
          printf("Shape ID %d not found or inactive.\n", id);
        }
      } else {
        printf("Usage: modify <id> <parameters...>\n");
      }
    } else if (strcmp(cmd, "clear") == 0) {
      shape_count = 0;
      next_id = 1;
      clear_canvas();
      printf("Canvas cleared!\n");
    } else if (strcmp(cmd, "help") == 0) {
      printf("Available Commands:\n");
      printf("  add line <x1> <y1> <x2> <y2>\n");
      printf("  add rect <x> <y> <w> <h>\n");
      printf("  add circle <cx> <cy> <r>\n");
      printf("  add tri <x1> <y1> <x2> <y2> <x3> <y3>\n");
      printf("  delete <id>\n");
      printf("  modify <id> <parameters...>\n");
      printf("  list\n");
      printf("  show\n");
      printf("  clear\n");
      printf("  help\n");
      printf("  exit\n");
    } else {
      printf("Unknown command. Type 'help' for a list of commands.\n");
    }
  }

  return 0;
}
