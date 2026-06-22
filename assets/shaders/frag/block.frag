#version 330 core

in vec2 TexCoord;
in vec3 FaceNorm;

out vec4 FragColor;

uniform sampler2D blockTop;
uniform sampler2D blockSide;
uniform sampler2D blockBottom;

void main() {
    if (FaceNorm.y > 0.5) {
        FragColor = texture(blockTop, TexCoord);
    } else if (FaceNorm.y < -0.5) {
        FragColor = texture(blockBottom, TexCoord);
    } else {
        FragColor = texture(blockSide, TexCoord);
    }
}
