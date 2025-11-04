#include "space_render.hh"

int main(void) {
  space::renderer space_renderer;
  
  space_renderer.init();
  space_renderer.render();

  return 0;
}
