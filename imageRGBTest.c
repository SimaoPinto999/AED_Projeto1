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



  printf("\n10) ImageSegmentation Test\n");
  printf("10.1) ImageRegionFillingRecursive\n");
  int n_regions;
  Image original1 = ImageLoadPBM("img/maze1.pbm");
  Image original2 = ImageLoadPBM("img/maze2.pbm");
  Image original3 = ImageLoadPBM("img/maze3.pbm");

  Image maze1_copy1 = ImageCopy(original1);
  Image maze2_copy1 = ImageCopy(original2);
  Image maze3_copy1 = ImageCopy(original3);

  printf("Teste 1:\n");
  n_regions = ImageSegmentation(maze1_copy1, ImageRegionFillingRecursive);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  
  printf("Teste 2:\n");
  n_regions = ImageSegmentation(maze2_copy1, ImageRegionFillingRecursive);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  
  printf("Teste 3:\n");
  n_regions = ImageSegmentation(maze3_copy1, ImageRegionFillingRecursive);
  printf("Foram encontradas %d regiões brancas.\n", n_regions); 
  
  ImageSavePPM(maze1_copy1, "img/maze1_recursive.ppm");
  ImageSavePPM(maze2_copy1, "img/maze2_recursive.ppm");
  ImageSavePPM(maze3_copy1, "img/maze3_recursive.ppm");

  ImageDestroy(&maze1_copy1);
  ImageDestroy(&maze2_copy1);
  ImageDestroy(&maze3_copy1);

  printf("\n10.2) ImageRegionFillingWithQUEUE\n");
  Image maze1_copy2 = ImageCopy(original1);
  Image maze2_copy2 = ImageCopy(original2);
  Image maze3_copy2 = ImageCopy(original3);

  printf("Teste 1:\n");
  n_regions = ImageSegmentation(maze1_copy2, ImageRegionFillingWithQUEUE);
  printf("Foram encontradas %d regiões brancas.\n", n_regions); 
  printf("Teste 2:\n"); 
  n_regions = ImageSegmentation(maze2_copy2, ImageRegionFillingWithQUEUE);
  printf("Foram encontradas %d regiões brancas.\n", n_regions); 
  printf("Teste 3:\n"); 
  n_regions = ImageSegmentation(maze3_copy2, ImageRegionFillingWithQUEUE);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  

  ImageSavePPM(maze1_copy2, "img/maze1_queue.ppm");
  ImageSavePPM(maze2_copy2, "img/maze2_queue.ppm");
  ImageSavePPM(maze3_copy2, "img/maze3_queue.ppm");

  ImageDestroy(&maze1_copy2);
  ImageDestroy(&maze2_copy2);
  ImageDestroy(&maze3_copy2);

  printf("\n10.3) ImageRegionFillingWithSTACK\n");
  Image maze1_copy3 = ImageCopy(original1);
  Image maze2_copy3 = ImageCopy(original2);
  Image maze3_copy3 = ImageCopy(original3);

  printf("Teste 1:\n");
  n_regions = ImageSegmentation(maze1_copy3, ImageRegionFillingWithSTACK);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  
  printf("Teste 2:\n");
  n_regions = ImageSegmentation(maze2_copy3, ImageRegionFillingWithSTACK);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  
  printf("Teste 3:\n");
  n_regions = ImageSegmentation(maze3_copy3, ImageRegionFillingWithSTACK);
  printf("Foram encontradas %d regiões brancas.\n", n_regions);  

  ImageSavePPM(maze1_copy3, "img/maze1_stack.ppm");
  ImageSavePPM(maze2_copy3, "img/maze2_stack.ppm");
  ImageSavePPM(maze3_copy3, "img/maze3_stack.ppm");

  ImageDestroy(&maze1_copy3);
  ImageDestroy(&maze2_copy3);
  ImageDestroy(&maze3_copy3);


  ImageDestroy(&original1);
  ImageDestroy(&original2);
  ImageDestroy(&original3);

  return 0;
}
