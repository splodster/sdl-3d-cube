#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#define SCREEN_WIDTH 900
#define SCREEN_HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_YELLOW 0xffffff00
#define COLOR_GREEN 0xff00ff00
#define COLOR_CYAN 0xff00ffff
#define COLOR_MAGENTA 0xffff00ff
#define COLOR_RED 0xffff0000
#define POINT_SIZE 5

#define COORDINDATE_OFFSET_X SCREEN_WIDTH / 2
#define COORDINDATE_OFFSET_Y SCREEN_HEIGHT / 2

#define FOCAL_LENGTH 300
#define CAMERA_DISTANCE 100

#define LENGTH 60
#define BREADTH 60
#define WIDTH 60

typedef struct {
  int x;
  int y;
  int z;
} Point;

void draw_line(SDL_Surface *surface, Point a, Point b);
Point project(Point p, float ax, float ay, float az);
void draw_cube_edges(SDL_Surface *surface, Point v[8], float ax, float ay,
                     float az);
void generate_cube(Point v[8], int length_x, int length_y, int length_z);

int main() {
  int i = 0;
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window =
      SDL_CreateWindow("", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  SDL_Surface *surface = SDL_GetWindowSurface(window);

  Point cube_points[8] = {0};
  generate_cube(cube_points, LENGTH, BREADTH, WIDTH);

  int running = 1;
  float angle_x = 0.0f;
  float angle_y = 0.0f;
  float angle_z = 0.0f;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = 0;
      }
    }
    SDL_FillRect(surface, NULL, 0);
    for (int i = 0; i < 8; i++) {
      draw_cube_edges(surface, cube_points, angle_x, angle_y, angle_z);
    }
    SDL_UpdateWindowSurface(window);

    angle_z += 0.01f;
    angle_x += 0.007f;
    angle_y += 0.005f;
    SDL_Delay(16);
  }

  return 0;
}

void draw_line(SDL_Surface *surface, Point a, Point b) {
  int dx = abs(b.x - a.x), sx = a.x < b.x ? 1 : -1;
  int dy = -abs(b.y - a.y), sy = a.y < b.y ? 1 : -1;
  int err = dx + dy;
  while (1) {
    SDL_Rect r = {a.x, a.y, 1, 1};
    SDL_FillRect(surface, &r, COLOR_RED);
    if (a.x == b.x && a.y == b.y)
      break;
    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      a.x += sx;
    }
    if (e2 <= dx) {
      err += dx;
      a.y += sy;
    }
  }
}

Point project(Point p, float ax, float ay, float az) {
  float x = p.x, y = p.y, z = p.z;

  // rotate around X
  float y1 = y * cos(ax) - z * sin(ax);
  float z1 = y * sin(ax) + z * cos(ax);

  // rotate around Y
  float x2 = x * cos(ay) + z1 * sin(ay);
  float z2 = -x * sin(ay) + z1 * cos(ay);

  // rotate around Z
  float x3 = x2 * cos(az) - y1 * sin(az);
  float y3 = x2 * sin(az) + y1 * cos(az);

  int fz = (int)z2 + CAMERA_DISTANCE;
  Point out;
  out.x = COORDINDATE_OFFSET_X + (int)(FOCAL_LENGTH * x3 / fz);
  out.y = COORDINDATE_OFFSET_Y - (int)(FOCAL_LENGTH * y3 / fz);
  out.z = 0;
  return out;
}

void draw_cube_edges(SDL_Surface *surface, Point v[8], float ax, float ay,
                     float az) {
  int edges[12][2] = {
      {0, 1}, {1, 2}, {2, 3}, {3, 0}, // back face
      {4, 5}, {5, 6}, {6, 7}, {7, 4}, // front face
      {0, 4}, {1, 5}, {2, 6}, {3, 7}  // connecting edges
  };
  for (int i = 0; i < 12; i++) {
    Point a = project(v[edges[i][0]], ax, ay, az);
    Point b = project(v[edges[i][1]], ax, ay, az);
    draw_line(surface, a, b);
  }
}

void generate_cube(Point v[8], int x_edge_length, int y_edge_length,
                   int z_edge_length) {
  int hx = x_edge_length / 2;
  int hy = y_edge_length / 2;
  int hz = z_edge_length / 2;

  v[0] = (Point){-hx, -hy, -hz};
  v[1] = (Point){hx, -hy, -hz};
  v[2] = (Point){hx, hy, -hz};
  v[3] = (Point){-hx, hy, -hz};
  v[4] = (Point){-hx, -hy, hz};
  v[5] = (Point){hx, -hy, hz};
  v[6] = (Point){hx, hy, hz};
  v[7] = (Point){-hx, hy, hz};
}
