// Paleta: indice = gris (0=aire, 1=hueso), forzando 1 canal.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <cstdio>

int main() {
  int w, h, channels;
  unsigned char *data =
      stbi_load("serie 2/LV_60_FEM_R.labels480.png", &w, &h, &channels, 1);
  if (!data) {
    printf("No se pudo cargar la imagen\n");
    return 1;
  }
  printf("w=%d h=%d channels_originales=%d\n", w, h, channels);

  long count0 = 0, count1 = 0, countOther = 0;
  for (long i = 0; i < (long)w * h; ++i) {
    if (data[i] == 0)
      count0++;
    else if (data[i] == 1)
      count1++;
    else
      countOther++;
  }
  printf("valor=0 (aire): %ld\n", count0);
  printf("valor=1 (hueso): %ld\n", count1);
  printf("otros valores: %ld\n", countOther);

  stbi_image_free(data);
  return 0;
}
