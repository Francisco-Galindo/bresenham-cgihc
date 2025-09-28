#version 330 core

// Atributo de vértice: las coordenadas lógicas de entrada (x, y)
layout (location = 0) in vec2 aPos;

// Uniforms: variables globales pasadas desde el programa C++
uniform vec2 u_resolution; // Dimensiones de la ventana (ancho, alto)
uniform vec2 u_viewCenter; // Centro lógico de la vista (el centro del círculo)
uniform float u_radius;    // Radio lógico del círculo

void main()
{
    // El objetivo es mapear nuestro "mundo lógico" a las Coordenadas de Dispositivo Normalizadas (NDC)
    // de OpenGL, que es un cubo de -1.0 a 1.0 en cada eje.

    // 1. Calcular la relación de aspecto de la ventana. Esto es crucial para evitar que el círculo se deforme.
    float aspectRatio = u_resolution.x / u_resolution.y;

    // 2. Determinar el tamaño de nuestra "cámara" o "vista" en el mundo lógico.
    // La regla es que el diámetro del círculo (2 * radio) debe ocupar 3/4 (0.75) del
    // espacio visible. Para lograr esto, definimos la altura de nuestra vista lógica (viewHeight) 
    // de tal manera que el diámetro del círculo sea el 75% de esa altura.
    //
    // 2 * u_radius = 0.75 * viewHeight  =>  viewHeight = (2.0 * u_radius) / 0.75
    //
    // Luego, calculamos el ancho de la vista (viewWidth) usando la relación de aspecto para
    // mantener las proporciones correctas.
    float viewHeight = (2.0 * u_radius) / 0.75;
    float viewWidth = viewHeight * aspectRatio;

    // 3. Transformar las coordenadas del vértice.
    // Primero, centramos la geometría en el origen de nuestra vista lógica.
    // Esto se hace restando el centro de la vista (que es el centro del círculo) a la posición del vértice.
    vec2 translatedPos = aPos - u_viewCenter;

    // 4. Escalar las coordenadas para que encajen en el espacio NDC (-1 a 1).
    // Dividimos la posición transladada por la mitad del tamaño de nuestra vista.
    // Se divide por la mitad porque el espacio NDC va de -1 a 1, teniendo un rango total de 2.
    vec2 ndcPos;
    ndcPos.x = translatedPos.x / (viewWidth / 2.0);
    ndcPos.y = translatedPos.y / (viewHeight / 2.0);

    // La variable especial gl_Position es la salida final del vertex shader.
    // Debe estar en "clip space" (coordenadas de recorte), que para proyecciones 2D es igual a NDC.
    gl_Position = vec4(ndcPos, 0.0, 1.0);

    // Opcional: Establecer el tamaño de los puntos que se dibujarán (en píxeles).
    // float point_size = 1.0625 * u_resolution.y * 0.75 / (u_radius * 2.0);
    float point_size = 1.03125 * u_resolution.y * 0.75 / (u_radius * 2.0);
    gl_PointSize = point_size < 1.0 ? 1.0 : point_size;
}
