#ifndef _SPACE_RENDERING_HH_
#define _SPACE_RENDERING_HH_

#include "space_shader.hh"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>

namespace space {

struct Camera {
  glm::vec3 pos = glm::vec3(0.0f, 0.0f, 20.0f);
  glm::vec3 front = glm::vec3(0.0f, 0.0f, 0.0f);
  glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

  float delta_time = 0.0f;
  float last_frame = 0.0f;

  bool first_mouse = true;
  float yaw = -90.0f;
  float pitch = 0.0f;
  float last_x = 800.0f / 2.0;
  float last_y = 600.0f / 2.0;
  float fov = 60.0f;
};

struct Mesh {
  unsigned int VBO, VAO, EBO;
  unsigned int indices_size;
};

struct Color {
  float r;
  float g;
  float b;
};

struct Body {
  Mesh mesh;
  glm::vec3 position;
  glm::vec3 velocity;
  float mass;
};

class Renderer {
  private:
    GLFWwindow* window;
    Shader shader;
    Camera camera;
    std::vector<Body> space_container;

  public:
    Renderer() {}
    int init();
    void process_input();
    Mesh generate_sphere(float radius, Color color);
    void calculate_gravity(float dt);
    void render();
};

}

#endif
