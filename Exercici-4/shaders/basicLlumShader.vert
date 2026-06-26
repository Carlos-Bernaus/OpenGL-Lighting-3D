#version 330 core

in vec3 vertex;
in vec3 normal;

in vec3  matamb;
in vec3  matdiff;
in vec3  matspec;
in float matshin;

uniform mat4 TG;
uniform mat4 Proj;
uniform mat4 View;

uniform vec3 posFocusEscenaSCO;
uniform vec3 posFocusBola0SCO;
uniform vec3 posFocusBola1SCO;
uniform vec3 posFocusBola2SCO;
uniform vec3 posFocusBola3SCO;

out vec3  fmatamb;
out vec3  fmatdiff;
out vec3  fmatspec;
out float fmatshin;
out vec3  fvertexSCO;
out vec3  fnormalSCO;
out vec3  fposFocusEscenaSCO;
out vec3  fposFocusBola0SCO;
out vec3  fposFocusBola1SCO;
out vec3  fposFocusBola2SCO;
out vec3  fposFocusBola3SCO;


void main()
{	
    // Passem les dades al fragment shader
    fmatamb  = matamb;
    fmatdiff = matdiff;
    fmatspec = matspec;
    fmatshin = matshin;

    fvertexSCO = vec3(View * TG * vec4(vertex, 1.0));
    mat3 NormalMatrix = inverse(transpose(mat3(View * TG)));
    fnormalSCO = normalize(NormalMatrix * normal);

    fposFocusEscenaSCO = posFocusEscenaSCO;
    fposFocusBola0SCO  = posFocusBola0SCO;
    fposFocusBola1SCO  = posFocusBola1SCO;
    fposFocusBola2SCO  = posFocusBola2SCO;
    fposFocusBola3SCO  = posFocusBola3SCO;

    gl_Position = Proj * View * TG * vec4 (vertex, 1.0);
}
