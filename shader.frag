#version 330 core

// Variable de salida que representa el color final del píxel (fragmento).
out vec4 FragColor;

// Uniform para recibir el color desde el programa C++.
uniform vec3 u_color;

void main()
{
    // Simplemente asignamos el color uniforme a la salida.
    // El cuarto componente (alfa) se establece en 1.0 para opacidad total.
    FragColor = vec4(u_color, 1.0);
}
