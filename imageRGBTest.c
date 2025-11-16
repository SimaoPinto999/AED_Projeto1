// imageRGBTest - A program that performs some operations on RGB images.
//
// This program is an example use of the imageRGB module,
// a programming project for the course AED, DETI / UA.PT
//
// You may freely use and modify this code, NO WARRANTY, blah blah,
// as long as you give proper credit to the original and subsequent authors.
//
// The AED Team <jmadeira@ua.pt, jmr@ua.pt, ...>
// 2025

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "error.h"
#include "imageRGB.h"
#include "instrumentation.h"

int main(int argc, char* argv[]) {
  program_name = argv[0];
  if (argc != 1) {
    error(1, 0, "Usage: imageRGBTest");
  }

  ImageInit();

  // Creating and displaying some images

  printf("1) ImageCreate\n");
  Image white_image = ImageCreate(100, 100);
  //ImageRAWPrint(white_image);

  printf("2) ImageCreateChess(black)+ ImageSavePBM\n");
  Image image_chess_1 = ImageCreateChess(150, 120, 30, 0x000000);  // black
  //ImageRAWPrint(image_chess_1);
  ImageSavePBM(image_chess_1, "chess_image_1.pbm");

  printf("3) ImageCreateChess(red) + ImageSavePPM\n");
  Image image_chess_2 = ImageCreateChess(20, 20, 8, 0xff0000);  // red
  ImageRAWPrint(image_chess_2);
  ImageSavePPM(image_chess_2, "chess_image_2.ppm");

  printf("4) ImageCreateChess(all black)\n");
  Image black_image = ImageCreateChess(100, 100, 100, 0x000000);  // all black
  //ImageRAWPrint(black_image);
  ImageSavePBM(black_image, "black_image.pbm");

  printf("5) ImageCopy\n");
  Image copy_image = ImageCopy(image_chess_1);
  //ImageRAWPrint(copy_image);
  if (copy_image != NULL) {
    ImageSavePBM(copy_image, "copy_image.pbm");
  }

  printf("6) ImageLoadPBM\n");
  Image image_1 = ImageLoadPBM("img/feep.pbm");
  ImageRAWPrint(image_1);

  printf("7) ImageLoadPPM\n");
  Image image_2 = ImageLoadPPM("img/feep.ppm");
  ImageRAWPrint(image_2);

  printf("8) ImageCreatePalete\n");
  Image image_3 = ImageCreatePalete(4 * 32, 4 * 32, 4);
  ImageSavePPM(image_3, "palete.ppm");

  InstrReset();

  printf("9) ImageIsEqual\n");

  int numCaso = 1;
  Image img_A_1 = ImageCreate(100, 100);
  Image img_A_2 = ImageCreate(100, 101);

  int is_equal_A = ImageIsEqual(img_A_1, img_A_2); // Different dimensions
  unsigned long num_comparisons = InstrCount[0];
  InstrCount[numCaso++] = num_comparisons; // Store for next scenario

  printf("Resultado: %s\n", is_equal_A ? "Iguais" : "Diferentes");
  printf("Tamanho: 100x101 Pixels: 10100\n");
  printf("Comparações Registadas: %lu\n", num_comparisons);

  
  Image img_B_1 = ImageCreateChess(200, 150, 20, 0x00ff00);
  Image img_B_2 = ImageCopy(img_B_1);
 
  int is_equal_B = ImageIsEqual(img_B_1, img_B_2); // Same dimensions and content
  num_comparisons = InstrCount[0];
  InstrCount[numCaso++] = num_comparisons; // Store for next scenario

  printf("\nResultado: %s\n", is_equal_B ? "Iguais" : "Diferentes");
  printf("Tamanho: 200x150 Pixels: 30000\n");
  printf("Comparações Registadas: %ld\n", num_comparisons);

  Image img_C_1 = ImageCreateChess(64, 64, 8, 0x00FF00);
  Image img_C_2 = ImageCopy(img_C_1);

  int is_equal_C = ImageIsEqual(img_C_1, img_C_2); // Same dimensions and content
  num_comparisons = InstrCount[0];
  InstrCount[numCaso++] = num_comparisons; // Store for next scenario

  printf("\nResultado: %s\n", is_equal_C ? "Iguais" : "Diferentes");
  printf("Tamanho: 64x64 Pixels: 4096\n");
  printf("Comparações Registadas: %ld\n", num_comparisons);

  Image img_D_1 = ImageCreateChess(300, 300, 100, 0x800080);
  Image img_D_2 = ImageCreateChess(300, 300, 101, 0x800080);

  int is_equal_D = ImageIsEqual(img_D_1, img_D_2); // Same dimensions, different content
  num_comparisons = InstrCount[0];
  InstrCount[numCaso++] = num_comparisons; // Store for next scenario

  printf("\nResultado: %s\n", is_equal_D ? "Iguais" : "Diferentes");
  printf("Tamanho: 300x300 Pixels: 90000\n");
  printf("Comparações Registadas: %ld\n", num_comparisons);

  Image img_E_1 = ImageCreateChess(500, 300, 1, 0x0000FF);
  Image img_E_2 = ImageCreateChess(500, 300, 1, 0x0000FF);

  int is_equal_E = ImageIsEqual(img_E_1, img_E_2); // Same dimensions and content
  num_comparisons = InstrCount[0];
  InstrCount[numCaso++] = num_comparisons; // Store for next scenario

  printf("\nResultado: %s\n", is_equal_E ? "Iguais" : "Diferentes");
  printf("Tamanho: 500x300 Pixels: 150000\n");
  printf("Comparações Registadas: %ld\n", num_comparisons);

  /* Debug: Print InstrCount array
  for(int i = 0; i < 10; i++) {
    printf("\nCenário %d: Comparações Registadas = %lu\n", i, InstrCount[i]);
  }
  */

  printf("\nTabela de Comparações\n");
  printf("Cenário | Tamanho Imagem | Pixels   | Comparações Registadas\n");
  printf("---------------------------------------------------------\n");
  printf("   1    |     100x101    |  10100   | %lu\n", InstrCount[1]);
  printf("   2    |     200x150    |  30000   | %lu\n", InstrCount[2]);
  printf("   3    |      64x64     |  4096    | %lu\n", InstrCount[3]);
  printf("   4    |     300x300    |  90000   | %lu\n", InstrCount[4]);
  printf("   5    |     500x300    |  150000  | %lu\n", InstrCount[5]);

  printf("---------------------------------------------------------\n");
  printf("Melhor caso O(1) | Pior caso O(W x H) ou O(P)\n");
  printf("Sendo P o número de pixels da imagem, Height * Width\n");

  ImageDestroy(&img_A_1);
  ImageDestroy(&img_A_2);
  ImageDestroy(&img_B_1);
  ImageDestroy(&img_B_2);
  ImageDestroy(&img_C_1);
  ImageDestroy(&img_C_2);
  ImageDestroy(&img_D_1);
  ImageDestroy(&img_D_2);
  ImageDestroy(&img_E_1);
  ImageDestroy(&img_E_2);

  ImageDestroy(&white_image);
  ImageDestroy(&black_image);
  if (copy_image != NULL) {
    ImageDestroy(&copy_image);
  }
  ImageDestroy(&image_chess_1);
  ImageDestroy(&image_chess_2);
  ImageDestroy(&image_1);
  ImageDestroy(&image_2);
  ImageDestroy(&image_3);


  printf("\n10) ImageRegionFillingRecursive\n");
  printf("10.1) Flood fill numa imagem totalmente branca\n");

  Image img_fill101 = ImageCreate(5, 5);

  Image img_expected101 = ImageCreateChess(5, 5, 5, 0x000000);

  int filled101 = ImageRegionFillingRecursive(img_fill101, 0, 0, 1);

  printf("Pixels rotulados: %d (esperado: 25)\n", filled101);
  int equal101 = ImageIsEqual(img_fill101, img_expected101);
  printf("Imagem obtida == imagem esperada? %s\n", equal101 ? "SIM" : "NAO");

  assert(filled101 == 25);
  assert(equal101);

  
  printf("\n10.2) Flood fill numa região (bloco) de um padrão de xadrez\n");

  Image img_fill102 = ImageCreateChess(4, 4, 2, 0x000000);

  int filled102 = ImageRegionFillingRecursive(img_fill102, 1, 1, 2);

  printf("Pixels rotulados: %d (esperado: 4)\n", filled102);
  assert(filled102 == 4);


  printf("\n10.3) Flood fill numa palete onde cada pixel tem cor diferente\n");

  Image img_fill103 = ImageCreatePalete(8, 8, 1);

  int filled103 = ImageRegionFillingRecursive(img_fill103, 3, 4, 999);

  printf("Pixels rotulados: %d (esperado: 1)\n", filled103);
  assert(filled103 == 1);

  ImageDestroy(&img_fill101);
  ImageDestroy(&img_expected101);
  ImageDestroy(&img_fill102);
  ImageDestroy(&img_fill103);


  printf("\n11) ImageRegionFillingWithSTACK\n");
  printf("11.1) Flood fill numa imagem totalmente branca\n");

  Image img_fill111 = ImageCreate(5, 5);

  Image img_expected111 = ImageCreateChess(5, 5, 5, 0x000000);

  int filled111 = ImageRegionFillingWithSTACK(img_fill111, 0, 0, 1);

  printf("Pixels rotulados: %d (esperado: 25)\n", filled111);
  int equal111 = ImageIsEqual(img_fill111, img_expected111);
  printf("Imagem obtida == imagem esperada? %s\n", equal111 ? "SIM" : "NAO");

  assert(filled111 == 25);
  assert(equal111);

  
  printf("\n11.2) Flood fill numa região (bloco) de um padrão de xadrez\n");

  Image img_fill112 = ImageCreateChess(4, 4, 2, 0x000000);

  int filled112 = ImageRegionFillingWithSTACK(img_fill112, 1, 1, 2);

  printf("Pixels rotulados: %d (esperado: 4)\n", filled112);
  assert(filled112 == 4);


  printf("\n11.3) Flood fill numa palete onde cada pixel tem cor diferente\n");

  Image img_fill113 = ImageCreatePalete(8, 8, 1);

  int filled113 = ImageRegionFillingWithSTACK(img_fill113, 3, 4, 999);

  printf("Pixels rotulados: %d (esperado: 1)\n", filled113);
  assert(filled113 == 1);

  ImageDestroy(&img_fill111);
  ImageDestroy(&img_expected111);
  ImageDestroy(&img_fill112);
  ImageDestroy(&img_fill113);

  printf("\n12) ImageRegionFillingWithQUEUE\n");
  printf("12.1) Flood fill numa imagem totalmente branca\n");

  Image img_fill121 = ImageCreate(5, 5);

  Image img_expected121 = ImageCreateChess(5, 5, 5, 0x000000);

  int filled121 = ImageRegionFillingWithSTACK(img_fill121, 0, 0, 1);

  printf("Pixels rotulados: %d (esperado: 25)\n", filled121);
  int equal121 = ImageIsEqual(img_fill121, img_expected121);
  printf("Imagem obtida == imagem esperada? %s\n", equal121 ? "SIM" : "NAO");

  assert(filled121 == 25);
  assert(equal121);

  
  printf("\n12.2) Flood fill numa região (bloco) de um padrão de xadrez\n");

  Image img_fill122 = ImageCreateChess(4, 4, 2, 0x000000);

  int filled122 = ImageRegionFillingWithSTACK(img_fill122, 1, 1, 2);

  printf("Pixels rotulados: %d (esperado: 4)\n", filled122);
  assert(filled122 == 4);


  printf("\n12.3) Flood fill numa palete onde cada pixel tem cor diferente\n");

  Image img_fill123 = ImageCreatePalete(8, 8, 1);

  int filled123 = ImageRegionFillingWithSTACK(img_fill123, 3, 4, 999);

  printf("Pixels rotulados: %d (esperado: 1)\n", filled123);
  assert(filled123 == 1);

  ImageDestroy(&img_fill121);
  ImageDestroy(&img_expected121);
  ImageDestroy(&img_fill122);
  ImageDestroy(&img_fill123);


  printf("\n13) ImageSegmentation\n");

  FillingFunction segFuncs[] = {
    ImageRegionFillingRecursive,
    ImageRegionFillingWithSTACK,
    ImageRegionFillingWithQUEUE
  };
  const char* segNames[] = {
    "ImageRegionFillingRecursive",
    "ImageRegionFillingWithSTACK",
    "ImageRegionFillingWithQUEUE"
  };

  for (int f = 0; f < 3; f++) {
    FillingFunction fillFunct = segFuncs[f];
    printf("\n13.%d) ImageSegmentation com %s\n", f + 1, segNames[f]);

    // 13.x.1) Imagem totalmente branca -> 1 região
    printf("13.%d.1) Segmentação de imagem totalmente branca\n", f + 1);

    Image img_seg1 = ImageCreate(5, 5);

    int regions11 = ImageSegmentation(img_seg1, fillFunct);
    printf("Regiões encontradas: %d (esperado: 1)\n", regions11);
    assert(regions11 == 1);

    // Deve ter acrescentado 1 cor à LUT (WHITE e BLACK -> +1)
    uint16 colors_after1 = ImageColors(img_seg1);
    printf("Num. de cores após segmentação: %u (esperado: 3)\n", colors_after1);
    assert(colors_after1 == 3);

    // Segunda vez não deve encontrar mais regiões brancas
    int regions12 = ImageSegmentation(img_seg1, fillFunct);
    printf("Regiões encontradas na 2ª chamada: %d (esperado: 0)\n", regions12);
    assert(regions12 == 0);


    // 13.x.2) Padrão de xadrez 4x4 (edge=2) -> 2 regiões brancas
    printf("\n13.%d.2) Segmentação de padrão de xadrez (4x4, edge=2)\n", f + 1);

    // Padrão:
    // [B B]
    // [B B]
    // [W W]
    // [W W]
    // (ou equivalente, mas com 2 blocos de branco desconectados)
    Image img_seg2 = ImageCreateChess(4, 4, 2, 0x000000);

    int regions21 = ImageSegmentation(img_seg2, fillFunct);
    printf("Regiões encontradas: %d (esperado: 2)\n", regions21);
    assert(regions21 == 2);

    // Depois de segmentar, não deve restar branco
    int regions22 = ImageSegmentation(img_seg2, fillFunct);
    printf("Regiões encontradas na 2ª chamada: %d (esperado: 0)\n", regions22);
    assert(regions22 == 0);

    // LUT: WHITE, BLACK, + duas cores novas para as 2 regiões
    uint16 colors_after2 = ImageColors(img_seg2);
    printf("Num. de cores após segmentação: %u (esperado: 4)\n", colors_after2);
    assert(colors_after2 == 4);

    // 13.x.3) Imagem sem pixeis brancos -> 0 regiões
    printf("\n13.%d.3) Segmentação de imagem sem pixeis brancos\n", f + 1);

    // Começa tudo branco
    Image img_seg3 = ImageCreate(3, 3);

    // Pintar tudo com label 1 (preto) usando uma das funções de filling
    // (não interessa qual, o resultado é todo != 0)
    ImageRegionFillingWithSTACK(img_seg3, 0, 0, 1);

    int regions3 = ImageSegmentation(img_seg3, fillFunct);
    printf("Regiões encontradas: %d (esperado: 0)\n", regions3);
    assert(regions3 == 0);

    // LUT continua só com WHITE e BLACK
    uint16 colors_after3 = ImageColors(img_seg3);
    printf("Num. de cores após segmentação: %u (esperado: 2)\n", colors_after3);
    assert(colors_after3 == 2);

    ImageDestroy(&img_seg1);
    ImageDestroy(&img_seg2);
    ImageDestroy(&img_seg3);
  }

  return 0;
}
