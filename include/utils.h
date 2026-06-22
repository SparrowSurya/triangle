#ifndef UTILS_H
#define UTILS_H

#define TEXTURE_PATH(name) ("assets/textures/" name)
#define VERT_SHADER_PATH(name) ("assets/shaders/vert/" name)
#define FRAG_SHADER_PATH(name) ("assets/shaders/frag/" name)

void loadTexture(const char* filename, unsigned int *texture);

#endif