#version 330 core

in vec3  fmatamb;
in vec3  fmatdiff;
in vec3  fmatspec;
in float fmatshin;

in vec3  fvertexSCO;
in vec3  fnormalSCO;
in vec3  fposFocusEscenaSCO;
in vec3  fposFocusBola0SCO;
in vec3  fposFocusBola1SCO;
in vec3  fposFocusBola2SCO;
in vec3  fposFocusBola3SCO;

uniform bool llumEscenaEncesa;
uniform bool llumBola0Encesa;
uniform bool llumBola1Encesa;
uniform bool llumBola2Encesa;
uniform bool llumBola3Encesa;

const vec3 llumAmbient = vec3(0.1, 0.1, 0.1);
out vec4 FragColor;


vec3 Ambient() {
  return llumAmbient*fmatamb;
}

vec3 Difus (vec3 NormSCO, vec3 L, vec3 colFocus)
{
  // Fixeu-vos que SOLS es retorna el terme de Lambert!
  // S'assumeix que els vectors que es reben com a paràmetres estan normalitzats
  vec3 colRes = vec3(0);
  if (dot (L, NormSCO) > 0)
    colRes = colFocus * fmatdiff * dot (L, NormSCO);
  return (colRes);
}

vec3 Especular (vec3 NormSCO, vec3 L, vec3 vertSCO, vec3 colFocus)
{
  // Fixeu-vos que SOLS es retorna el terme especular!
  // Assumim que els vectors estan normalitzats
  vec3 colRes = vec3 (0);
  // Si la llum ve de darrera o el material és mate no fem res
  if ((dot(NormSCO,L) < 0) || (fmatshin == 0))
    return colRes;  // no hi ha component especular

  vec3 R = reflect(-L, NormSCO); // equival a: 2.0*dot(NormSCO,L)*NormSCO - L;
  vec3 V = normalize(-vertSCO); // perquè la càmera està a (0,0,0) en SCO

  if (dot(R, V) < 0)
    return colRes;  // no hi ha component especular

  float shine = pow(max(0.0, dot(R, V)), fmatshin);
  return (colRes + fmatspec * colFocus * shine);
}

void main()
{
    vec3 normSCO = normalize(fnormalSCO);
    vec3 colorAcumulat = vec3(0.0);

    if (llumEscenaEncesa) {
        vec3 colFocusEscena = vec3(0.4, 0.4, 0.4);
        vec3 L_escena = normalize(fposFocusEscenaSCO - fvertexSCO);
        colorAcumulat += Difus(normSCO, L_escena, colFocusEscena) + Especular(normSCO, L_escena, fvertexSCO, colFocusEscena);
    }

    if (llumBola0Encesa) {
        vec3 colFocus0 = vec3(0.4, 0.0, 0.0);
        vec3 L_0 = normalize(fposFocusBola0SCO - fvertexSCO);
        colorAcumulat += Difus(normSCO, L_0, colFocus0) + Especular(normSCO, L_0, fvertexSCO, colFocus0);
    }

    if (llumBola1Encesa) {
        vec3 colFocus1 = vec3(0.0, 0.4, 0.0);
        vec3 L_1 = normalize(fposFocusBola1SCO - fvertexSCO);
        colorAcumulat += Difus(normSCO, L_1, colFocus1) + Especular(normSCO, L_1, fvertexSCO, colFocus1);
    }

    if (llumBola2Encesa) {
        vec3 colFocus2 = vec3(0.0, 0.0, 0.4);
        vec3 L_2 = normalize(fposFocusBola2SCO - fvertexSCO);
        colorAcumulat += Difus(normSCO, L_2, colFocus2) + Especular(normSCO, L_2, fvertexSCO, colFocus2);
    }

    if (llumBola3Encesa) {
        vec3 colFocus3 = vec3(0.4, 0.4, 0.0);
        vec3 L_3 = normalize(fposFocusBola3SCO - fvertexSCO);
        colorAcumulat += Difus(normSCO, L_3, colFocus3) + Especular(normSCO, L_3, fvertexSCO, colFocus3);
    }

    vec3 fcolor = Ambient() + colorAcumulat;
    FragColor = vec4(fcolor, 1.0);
}
