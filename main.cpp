#include <raylib.h>
#include <vector>

class vec3 {
public:
  float x, y, z;
  vec3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector2 project(vec3 v) const { return {v.x / v.z, v.y / v.z}; }
  void translate_z(float z) { this->z += z; }
  void rotate_xz(float angle) {
    float s = sin(angle);
    float c = cos(angle);

    float x0 = x * c - z * s;
    float z0 = x * s + z * c;

    this->x = x0;
    this->z = z0;
  }
};

class cube_visualizer {
public:
  cube_visualizer() {
    InitWindow(WIDTH, HEIGHT, "3D-Cube");
    SetTargetFPS(60);

    vecs = {{0.25, 0.25, 0.25},   {-0.25, 0.25, 0.25},
            {0.25, -0.25, 0.25},  {-0.25, -0.25, 0.25},

            {0.25, 0.25, -0.25},  {-0.25, 0.25, -0.25},
            {0.25, -0.25, -0.25}, {-0.25, -0.25, -0.25}};

    edges = {{0, 1}, {1, 3}, {3, 2}, {2, 0}, {4, 5}, {5, 7},
             {7, 6}, {6, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
  }

  void main() {
    while (!WindowShouldClose()) {
      rotation_angle += 0.02f; // Winkel erhöhen

      BeginDrawing();
      ClearBackground(BLACK);

      for (auto &e : edges) {
        vec3 a = vecs[e.first];
        vec3 b = vecs[e.second];

        a.rotate_xz(rotation_angle);
        b.rotate_xz(rotation_angle);

        a.z += z_offset;
        b.z += z_offset;

        if (a.z > 0.1f && b.z > 0.1f) {
          Vector2 pa = a.project(a);
          Vector2 pb = b.project(b);

          int ax = WIDTH / 2 + pa.x * 400;
          int ay = HEIGHT / 2 + pa.y * 400;
          int bx = WIDTH / 2 + pb.x * 400;
          int by = HEIGHT / 2 + pb.y * 400;

          DrawLine(ax, ay, bx, by, GREEN);
        }
      }
      EndDrawing();
    }
  }

private:
  const int WIDTH{800};
  const int HEIGHT{800};

  float rotation_angle = 0.0f;
  float z_offset = 1.0f;

  std::vector<vec3> vecs;
  std::vector<std::pair<int, int>> edges;
};

int main() {
  cube_visualizer instance;
  instance.main();
}
