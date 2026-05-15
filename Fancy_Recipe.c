#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
// #include <windows.h>

#define MAX_RESEP 100
#define MAX_BAHAN 100
#define MAX_LANGKAH 2000
#define MAX_ALAT 100
#define biruneon "\033[38;5;12m"
#define hijauneon "\033[38;5;10m"
#define merahneon "\033[38;5;9m"
#define kuningneon "\033[1;93m"
#define reset "\033[0m"
#define ungu "\033[38;5;13m"
#define cyan "\033[38;5;14m" 
#define birumuda "\033[38;5;45m"
#define hijautosca "\033[38;5;43m"
#define magenta "\033[35m" 
#define pinkneon "\033[38;5;200m" 
#define perak "\033[38;5;7m"        
#define hijaupistachio "\033[38;5;121m"
#define unguviolet "\033[38;5;129m"

typedef struct {
    char judul[50];
    char kategori[20];
    char bahan[MAX_BAHAN];
    char alat[MAX_ALAT];
    char langkah[MAX_LANGKAH];
    char jenisAppetizer[10];
    char asalRecipe[50];
    char creator[50]; 
    int kalori;
    int waktuMemasak;
} Resep;

Resep daftarResep[MAX_RESEP];
int totalResep = 0;

void cariBerdasarkanBahan() {
    char bahanDicari[MAX_BAHAN];
    printf("Enter the ingredients you want to search: ");
    scanf(" %[^\n]s", bahanDicari);

    for(int i = 0; i < strlen(bahanDicari); i++) {
        bahanDicari[i] = tolower(bahanDicari[i]);
    }

    printf("\nRecipes with ingredients '%s':\n", bahanDicari);
    int ditemukan = 0;
    for (int i = 0; i < totalResep; i++) {
        char bahan[MAX_BAHAN];
        for(int j = 0; j < strlen(daftarResep[i].bahan); j++) {
            bahan[j] = tolower(daftarResep[i].bahan[j]);
        }
        // Cek apakah bahan yang dicari ada dalam daftar bahan resep
        if (strstr(bahan, bahanDicari) != NULL) {
            printf("\nRecipe %d:\n", i + 1);
            printf("Dish Name: %s\n", daftarResep[i].judul);
            printf("Category: %s\n", daftarResep[i].kategori);
            printf("Origin: %s\n", daftarResep[i].asalRecipe);
            printf("Ingredients:\n%s", daftarResep[i].bahan);
            printf("Utensils:\n%s", daftarResep[i].alat);
            printf("Steps:\n%s\n", daftarResep[i].langkah);
            printf("Calories: %d kcal\n", daftarResep[i].kalori);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("There is no recipe with that ingredient.\n");
    }
}


void cariBerdasarkanKalori() {
    if (totalResep == 0) {
        printf("No recipes have been added yet.\n");
        return;
    }

    int pilihan;
    printf("Choose an option:\n");
    printf("1. Show recipe with the least calories\n");
    printf("2. Show recipe with the most calories\n");
    printf("3. Sort recipes from least to most calories\n");
    printf("4. Sort recipes from most to least calories\n");
    printf("Enter your choice (1-4): ");
    scanf("%d", &pilihan);

    Resep temp[MAX_RESEP];
    for (int i = 0; i < totalResep; i++) {
        temp[i] = daftarResep[i];
    }

    switch (pilihan) {
        case 1: {
            // Show recipe with the least calories
            int minKaloriIndex = 0;
            for (int i = 1; i < totalResep; i++) {
                if (temp[i].kalori < temp[minKaloriIndex].kalori) {
                    minKaloriIndex = i;
                }
            }
            printf("\nRecipe with the least calories:\n");
            printf("Dish Name: %s\n", temp[minKaloriIndex].judul);
            printf("Category: %s\n", temp[minKaloriIndex].kategori);
            printf("Origin: %s\n", temp[minKaloriIndex].asalRecipe);
            printf("Ingredients:\n%s", temp[minKaloriIndex].bahan);
            printf("Utensils:\n%s", temp[minKaloriIndex].alat);
            printf("Steps:\n%s\n", temp[minKaloriIndex].langkah);
            printf("Calories: %d kcal\n", temp[minKaloriIndex].kalori);
            break;
        }
        case 2: {
            // Show recipe with the most calories
            int maxKaloriIndex = 0;
            for (int i = 1; i < totalResep; i++) {
                if (temp[i].kalori > temp[maxKaloriIndex].kalori) {
                    maxKaloriIndex = i;
                }
            }
            printf("\nRecipe with the most calories:\n");
            printf("Dish Name: %s\n", temp[maxKaloriIndex].judul);
            printf("Category: %s\n", temp[maxKaloriIndex].kategori);
            printf("Origin: %s\n", temp[maxKaloriIndex].asalRecipe);
            printf("Ingredients:\n%s", temp[maxKaloriIndex].bahan);
            printf("Utensils:\n%s", temp[maxKaloriIndex].alat);
            printf("Steps:\n%s\n", temp[maxKaloriIndex].langkah);
            printf("Calories: %d kcal\n", temp[maxKaloriIndex].kalori);
            break;
        }
        case 3: {
            // Sort recipes from least to most calories
            for (int i = 0; i < totalResep - 1; i++) {
                for (int j = i + 1; j < totalResep; j++) {
                    if (temp[i].kalori > temp[j].kalori) {
                        Resep swap = temp[i];
                        temp[i] = temp[j];
                        temp[j] = swap;
                    }
                }
            }
            printf("\nRecipes sorted from least to most calories:\n");
            for (int i = 0; i < totalResep; i++) {
                printf("\nDish Name: %s\n", temp[i].judul);
                printf("Category: %s\n", temp[i].kategori);
                printf("Origin: %s\n", temp[i].asalRecipe);
                printf("Ingredients:\n%s", temp[i].bahan);
                printf("Utensils:\n%s", temp[i].alat);
                printf("Steps:\n%s\n", temp[i].langkah);
                printf("Calories: %d kcal\n", temp[i].kalori);
                printf("------------------------\n");
            }
            break;
        }
        case 4: {
            // Sort recipes from most to least calories
            for (int i = 0; i < totalResep - 1; i++) {
                for (int j = i + 1; j < totalResep; j++) {
                    if (temp[i].kalori < temp[j].kalori) {
                        Resep swap = temp[i];
                        temp[i] = temp[j];
                        temp[j] = swap;
                    }
                }
            }
            printf("\nRecipes sorted from most to least calories:\n");
            for (int i = 0; i < totalResep; i++) {
                printf("\nDish Name: %s\n", temp[i].judul);
                printf("Category: %s\n", temp[i].kategori);
                printf("Origin: %s\n", temp[i].asalRecipe);
                printf("Ingredients:\n%s", temp[i].bahan);
                printf("Utensils:\n%s", temp[i].alat);
                printf("Steps:\n%s\n", temp[i].langkah);
                printf("Calories: %d kcal\n", temp[i].kalori);
                printf("------------------------\n");
            }
            break;
        }
        default:
            printf("Invalid input. Please enter a number between 1 and 4.\n");
            break;
    }
}

void cariBerdasarkanWaktu() {
    if (totalResep == 0) {
        printf("No recipes have been added yet.\n");
        return;
    }

    int pilihan;
    printf("Choose an option:\n");
    printf("1. Show recipe with the least cooking time\n");
    printf("2. Show recipe with the most cooking time\n");
    printf("3. Sort recipes from least to most cooking time\n");
    printf("4. Sort recipes from most to least cooking time\n");
    printf("Enter your choice (1-4): ");
    scanf("%d", &pilihan);

    Resep temp[MAX_RESEP];
    for (int i = 0; i < totalResep; i++) {
        temp[i] = daftarResep[i];
    }

    switch (pilihan) {
        case 1: {
            // Show recipe with the least cooking time
            int minWaktuIndex = 0;
            for (int i = 1; i < totalResep; i++) {
                if (temp[i].waktuMemasak < temp[minWaktuIndex].waktuMemasak) {
                    minWaktuIndex = i;
                }
            }
            printf("\nRecipe with the least cooking time:\n");
            printf("Cooking Time: %d minutes\n", temp[minWaktuIndex].waktuMemasak);
            printf("\nDish Name: %s\n", temp[minWaktuIndex].judul);
            printf("Category: %s\n", temp[minWaktuIndex].kategori);
            printf("Origin: %s\n", temp[minWaktuIndex].asalRecipe);
            printf("Ingredients:\n%s", temp[minWaktuIndex].bahan);
            printf("Utensils:\n%s", temp[minWaktuIndex].alat);
            printf("Steps:\n%s\n", temp[minWaktuIndex].langkah);
            printf("Calories: %d kcal\n", temp[minWaktuIndex].kalori);
            printf("------------------------\n");
            break;
        }
        case 2: {
            // Show recipe with the most cooking time
            int maxWaktuIndex = 0;
            for (int i = 1; i < totalResep; i++) {
                if (temp[i].waktuMemasak > temp[maxWaktuIndex].waktuMemasak) {
                    maxWaktuIndex = i;
                }
            }
            printf("\nRecipe with the most cooking time:\n");
            printf("Cooking Time: %d minutes\n", temp[maxWaktuIndex].waktuMemasak);
             printf("\nDish Name: %s\n", temp[maxWaktuIndex].judul);
            printf("Category: %s\n", temp[maxWaktuIndex].kategori);
            printf("Origin: %s\n", temp[maxWaktuIndex].asalRecipe);
            printf("Ingredients:\n%s", temp[maxWaktuIndex].bahan);
            printf("Utensils:\n%s", temp[maxWaktuIndex].alat);
            printf("Steps:\n%s\n", temp[maxWaktuIndex].langkah);
            printf("Calories: %d kcal\n", temp[maxWaktuIndex].kalori);
            printf("------------------------\n");
            break;
        }
        case 3: {
            // Sort recipes from least to most cooking time
            for (int i = 0; i < totalResep - 1; i++) {
                for (int j = i + 1; j < totalResep; j++) {
                    if (temp[i].waktuMemasak > temp[j].waktuMemasak) {
                        Resep swap = temp[i];
                        temp[i] = temp[j];
                        temp[j] = swap;
                    }
                }
            }
            printf("\nRecipes sorted from least to most cooking time:\n");
            for (int i = 0; i < totalResep; i++) {
            printf("Cooking Time: %d minutes\n", temp[i].waktuMemasak);
            printf("\nDish Name: %s\n", temp[i].judul);
            printf("Category: %s\n", temp[i].kategori);
            printf("Origin: %s\n", temp[i].asalRecipe);
            printf("Ingredients:\n%s", temp[i].bahan);
            printf("Utensils:\n%s", temp[i].alat);
            printf("Steps:\n%s\n", temp[i].langkah);
            printf("Calories: %d kcal\n", temp[i].kalori);
            printf("------------------------\n");
            }
            break;
        }
            case 4: {
            // Sort recipes from most to least cooking time
            for (int i = 0; i < totalResep - 1; i++) {
                for (int j = i + 1; j < totalResep; j++) {
                    if (temp[i].waktuMemasak < temp[j].waktuMemasak) {
                        Resep swap = temp[i];
                        temp[i] = temp[j];
                        temp[j] = swap;
                    }
                }
            }
            printf("\nRecipes sorted from most to least cooking time:\n");
            for (int i = 0; i < totalResep; i++) {
            printf("Cooking Time: %d minutes\n", temp[i].waktuMemasak);
            printf("\nDish Name: %s\n", temp[i].judul);
            printf("Category: %s\n", temp[i].kategori);
            printf("Origin: %s\n", temp[i].asalRecipe);
            printf("Ingredients:\n%s", temp[i].bahan);
            printf("Utensils:\n%s", temp[i].alat);
            printf("Steps:\n%s\n", temp[i].langkah);
            printf("Calories: %d kcal\n", temp[i].kalori);
            printf("------------------------\n");
            }
            break;
        }
        default:
            printf("Invalid input. Please enter a number between 1 and 4.\n");
            break;
    }
}

void tampilkanResepAppetizer() {
    // Check if there are any recipes available
    if (totalResep == 0) {
        printf("No recipes available.\n");
        return;
    }

    printf("\nAppetizer Recipe:\n");
    
    // Display list of appetizer recipes
    printf("\n=== Recipe List ===\n");
    for (int i = 0; i < totalResep; i++) {
        if (strcmp(daftarResep[i].kategori, "Appetizer") == 0 || strcmp(daftarResep[i].kategori, "appetizer") == 0) {
            printf("%d. %s\n", i + 1, daftarResep[i].judul);
        }
    }

    // Prompt user to choose a recipe
    int choice;
    char proceed;
    do {
        printf("\nSelect a recipe number to view details (1 - %d): ", totalResep);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear buffer
            continue;
        }

        if (choice < 1 || choice > totalResep) {
            printf("Invalid choice. Please select a number between 1 and %d.\n", totalResep);
        } else {
            break; // Valid input
        }
    } while (1);

    choice--; // Convert to 0-based index

    // Display details of the chosen recipe
    printf("\n%s=== Recipe Details ===%s\n", ungu, reset);
    printf("%sTitle: %s%s\n", hijaupistachio, reset, daftarResep[choice].judul);
    printf("%sCategory: %s%s\n", hijautosca, reset, daftarResep[choice].kategori);
    printf("%sOrigin: %s%s\n", birumuda, reset, daftarResep[choice].asalRecipe);

    // Split and display ingredients using strtok
    printf("%sIngredients:%s\n", magenta, reset);
    char ingredientsCopy[MAX_BAHAN];
    strncpy(ingredientsCopy, daftarResep[choice].bahan, MAX_BAHAN - 1);
    ingredientsCopy[MAX_BAHAN - 1] = '\0';

    char *token = strtok(ingredientsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display utensils using strtok
    printf("%sUtensils:%s\n", pinkneon, reset);
    char utensilsCopy[MAX_ALAT];
    strncpy(utensilsCopy, daftarResep[choice].alat, MAX_ALAT - 1);
    utensilsCopy[MAX_ALAT - 1] = '\0';

    token = strtok(utensilsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display steps using strtok
    printf("%sSteps:%s\n", unguviolet, reset);
    char stepsCopy[MAX_LANGKAH];
    strncpy(stepsCopy, daftarResep[choice].langkah, MAX_LANGKAH - 1);
    stepsCopy[MAX_LANGKAH - 1] = '\0';

    token = strtok(stepsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Display additional recipe details
    printf("%sCalorie       : %d kcal%s\n", hijaupistachio, daftarResep[choice].kalori, reset);
    printf("%sDuration      : %d minutes%s\n", hijautosca, daftarResep[choice].waktuMemasak, reset);
    printf("%sCreator       : %s%s\n", birumuda, daftarResep[choice].creator, reset);
}

void tampilkanResepMaincourse() {
    // Check if there are any recipes available
    if (totalResep == 0) {
        printf("No recipes available.\n");
        return;
    }

    printf("\nMaincourse Recipe:\n");
    
    // Display list of maincourse recipes
    printf("\n=== Recipe List ===\n");
    int nomor = 1;
    for (int i = 0; i < totalResep; i++) {
        if (strcmp(daftarResep[i].kategori, "Maincourse") == 0 || strcmp(daftarResep[i].kategori, "maincourse") == 0) {
            printf("%d. %s\n", nomor++, daftarResep[i].judul);
        }
    }

    // Prompt user to choose a recipe
    int choice;
    char proceed;
    do {
        printf("\nSelect a recipe number to view details (1 - %d): ", totalResep);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear buffer
            continue;
        }

        if (choice < 1 || choice > totalResep) {
            printf("Invalid choice. Please select a number between 1 and %d.\n", totalResep);
        } else {
            break; // Valid input
        }
    } while (1);

    choice--; // Convert to 0-based index

    // Display details of the chosen recipe
    printf("\n%s=== Recipe Details ===%s\n", ungu, reset);
    printf("%sTitle: %s%s\n", hijaupistachio, reset, daftarResep[choice].judul);
    printf("%sCategory: %s%s\n", hijautosca, reset, daftarResep[choice].kategori);
    printf("%sOrigin: %s%s\n", birumuda, reset, daftarResep[choice].asalRecipe);

    // Split and display ingredients using strtok
    printf("%sIngredients:%s\n", magenta, reset);
    char ingredientsCopy[MAX_BAHAN];
    strncpy(ingredientsCopy, daftarResep[choice].bahan, MAX_BAHAN - 1);
    ingredientsCopy[MAX_BAHAN - 1] = '\0';

    char *token = strtok(ingredientsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display utensils using strtok
    printf("%sUtensils:%s\n", pinkneon, reset);
    char utensilsCopy[MAX_ALAT];
    strncpy(utensilsCopy, daftarResep[choice].alat, MAX_ALAT - 1);
    utensilsCopy[MAX_ALAT - 1] = '\0';

    token = strtok(utensilsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display steps using strtok
    printf("%sSteps:%s\n", unguviolet, reset);
    char stepsCopy[MAX_LANGKAH];
    strncpy(stepsCopy, daftarResep[choice].langkah, MAX_LANGKAH - 1);
    stepsCopy[MAX_LANGKAH - 1] = '\0';

    token = strtok(stepsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Display additional recipe details
    printf("%sCalorie       : %d kcal%s\n", hijaupistachio, daftarResep[choice].kalori, reset);
    printf("%sDuration      : %d minutes%s\n", hijautosca, daftarResep[choice].waktuMemasak, reset);
    printf("%sCreator       : %s%s\n", birumuda, daftarResep[choice].creator, reset);
}

void tampilkanResepDessert() {
    // Check if there are any recipes available
    if (totalResep == 0) {
        printf("No recipes available.\n");
        return;
    }

    printf("\nDessert Recipe:\n");

    // Count how many dessert recipes exist
    int dessertCount = 0;
    for (int i = 0; i < totalResep; i++) {
        if (strcmp(daftarResep[i].kategori, "Dessert") == 0 || strcmp(daftarResep[i].kategori, "dessert") == 0) {
            dessertCount++;
        }
    }

    // If no dessert recipes found, inform the user
    if (dessertCount == 0) {
        printf("No dessert recipes available.\n");
        return;
    }

    // Display list of dessert recipes
    printf("\n=== Dessert Recipe List ===\n");
    int nomor = 1;
    for (int i = 0; i < totalResep; i++) {
        if (strcmp(daftarResep[i].kategori, "Dessert") == 0 || strcmp(daftarResep[i].kategori, "dessert") == 0) {
            printf("%d. %s\n", nomor++, daftarResep[i].judul);
        }
    }

    // Prompt user to choose a recipe
    int choice;
    char proceed;
    do {
        printf("\nSelect a recipe number to view details (1 - %d): ", dessertCount);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear buffer
            continue;
        }

        if (choice < 1 || choice > dessertCount) {
            printf("Invalid choice. Please select a number between 1 and %d.\n", dessertCount);
        } else {
            break; // Valid input
        }
    } while (1);

    // Find the index of the chosen recipe (adjusting for dessert recipe index)
    int dessertIndex = -1;
    int count = 0;
    for (int i = 0; i < totalResep; i++) {
        if (strcmp(daftarResep[i].kategori, "Dessert") == 0 || strcmp(daftarResep[i].kategori, "dessert") == 0) {
            count++;
            if (count == choice) {
                dessertIndex = i;
                break;
            }
        }
    }

    if (dessertIndex == -1) {
        printf("Error: Recipe not found.\n");
        return;
    }

    // Display details of the chosen recipe
    printf("\n%s=== Recipe Details ===%s\n", ungu, reset);
    printf("%sTitle: %s%s\n", hijaupistachio, reset, daftarResep[dessertIndex].judul);
    printf("%sCategory: %s%s\n", hijautosca, reset, daftarResep[dessertIndex].kategori);
    printf("%sOrigin: %s%s\n", birumuda, reset, daftarResep[dessertIndex].asalRecipe);

    // Split and display ingredients using strtok
    printf("%sIngredients:%s\n", magenta, reset);
    char ingredientsCopy[MAX_BAHAN];
    strncpy(ingredientsCopy, daftarResep[dessertIndex].bahan, MAX_BAHAN - 1);
    ingredientsCopy[MAX_BAHAN - 1] = '\0';

    char *token = strtok(ingredientsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display utensils using strtok
    printf("%sUtensils:%s\n", pinkneon, reset);
    char utensilsCopy[MAX_ALAT];
    strncpy(utensilsCopy, daftarResep[dessertIndex].alat, MAX_ALAT - 1);
    utensilsCopy[MAX_ALAT - 1] = '\0';

    token = strtok(utensilsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display steps using strtok
    printf("%sSteps:%s\n", unguviolet, reset);
    char stepsCopy[MAX_LANGKAH];
    strncpy(stepsCopy, daftarResep[dessertIndex].langkah, MAX_LANGKAH - 1);
    stepsCopy[MAX_LANGKAH - 1] = '\0';

    token = strtok(stepsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Display additional recipe details
    printf("%sCalorie       : %d kcal%s\n", hijaupistachio, daftarResep[dessertIndex].kalori, reset);
    printf("%sDuration      : %d minutes%s\n", hijautosca, reset, daftarResep[dessertIndex].waktuMemasak);
    printf("%sCreator       : %s%s\n", birumuda, daftarResep[dessertIndex].creator, reset);
}



void tampilkanResepBerdasarkanAsal() {
    char asalDicari[50];
    printf("Enter the origin you want to search: ");
    scanf(" %[^\n]s", asalDicari);
    
    for(int i = 0; i < strlen(asalDicari); i++) {
        asalDicari[i] = tolower(asalDicari[i]);
    }

printf("\nRecipipe by Origin '%s':\n", asalDicari);
    int ditemukan = 0;
    for (int i = 0; i < totalResep; i++) {
        char asalRecipe[50];
        for(int j = 0; j < strlen(daftarResep[i].asalRecipe); j++) {
            asalRecipe[j] = tolower(daftarResep[i].asalRecipe[j]);
        }
        // Cek apakah bahan yang dicari ada dalam daftar bahan resep
        if (strstr(asalRecipe,asalDicari) != NULL) {
            printf("\nRecipe %d:\n", i + 1);
            printf("Dish Name: %s\n", daftarResep[i].judul);
            printf("Category: %s\n", daftarResep[i].kategori);
            printf("Origin: %s\n", daftarResep[i].asalRecipe); 
            printf("Ingredients:\n%s", daftarResep[i].bahan);
            printf("Utensils:\n%s", daftarResep[i].alat);
            printf("Steps:\n%s\n", daftarResep[i].langkah);
            printf("Calories: %d kcal\n", daftarResep[i].kalori);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("There is no recipe from that origin.\n");
    }
}


void rekomendasiResep(int jumlah) {
    if (totalResep == 0) {
        printf("No recipes have been added yet.\n");
        return;
    }

    srand(time(0)); 
    for (int i = 0; i < jumlah; i++) {
        int randomIndex = rand() % totalResep; 
        Resep resepAcak = daftarResep[randomIndex]; 

        printf("\nRecipe Recommendation %d:\n", i + 1);
        printf("Dish Name: %s\n", resepAcak.judul);
        printf("Category: %s\n", resepAcak.kategori);
        printf("Origin: %s\n", resepAcak.asalRecipe);
        printf("Ingredients:\n%s", resepAcak.bahan);
        printf("Utensils:\n%s", resepAcak.alat);
        printf("Steps:\n%s\n", resepAcak.langkah);
        printf("Calories: %d kcal\n", resepAcak.kalori);
    }
}

void clearScreen() {
    system("cls");
}

void simpanResepKeFile() {
    FILE *file = fopen("fancyrecipe.txt", "a"); 
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        return;
    }
    
    for (int i = 0; i < totalResep; i++) {
        fprintf(file, "%s;%s;%s;%s;%s;%s;%d;%d;%s\n", 
        daftarResep[i].judul, 
        daftarResep[i].kategori, 
        daftarResep[i].asalRecipe,
        daftarResep[i].bahan, 
        daftarResep[i].alat, 
        daftarResep[i].langkah, 
        daftarResep[i].kalori,
        daftarResep[i].waktuMemasak,
        daftarResep[i].creator); // Save creator's name
    }
    
    fclose(file);
    printf("\nRecipe successfully added to 'fancyrecipe.txt'.\n");
}



void ambilResepDariFile() {
    FILE *file = fopen("fancyrecipe.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        return;
    }

    totalResep = 0; 
    while (fscanf(file, "%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%d;%d;%[^\n]\n", 
                  daftarResep[totalResep].judul, 
                  daftarResep[totalResep].kategori, 
                  daftarResep[totalResep].asalRecipe,
                  daftarResep[totalResep].bahan, 
                  daftarResep[totalResep].alat, 
                  daftarResep[totalResep].langkah, 
                  &daftarResep[totalResep].kalori,
                  &daftarResep[totalResep].waktuMemasak,
                  daftarResep[totalResep].creator)==9)
    {
        totalResep++;
        if (totalResep >= MAX_RESEP) { 
            printf("Warning: Maximum recipe capacity reached.\n");
            break;
        }
    }

    fclose(file);
    printf("Successfully retrieved %d recipes from file.\n", totalResep);
}

void simpanResepKeFileOverwrite(const char *filename) {
    FILE *file = fopen(filename, "w"); // "w" untuk menimpa file
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        return;
    }

    for (int i = 0; i < totalResep; i++) {
        fprintf(file, "%s;%s;%s;%s;%s;%s;%d;%d;%s\n", 
                daftarResep[i].judul, 
                daftarResep[i].kategori,
				daftarResep[i].asalRecipe,
                daftarResep[i].bahan, 
                daftarResep[i].alat, 
                daftarResep[i].langkah, 
                daftarResep[i].kalori,
                daftarResep[i].waktuMemasak,
                daftarResep[i].creator);
    }

    fclose(file);
}

void editResep() {
    int index;
     // Display list of recipe titles
    printf("\n=== Recipe List ===\n");
    for (int i = 0; i < totalResep; i++) {
        printf("%d. %s\n", i + 1, daftarResep[i].judul);
    }
    printf("\nEnter the index of the recipe you want to edit (1 to %d): ", totalResep);
    scanf("%d", &index);
    index--;  // Adjust index to match the array (since arrays are 0-based)

    if (index < 0 || index >= totalResep) {
        printf("Invalid recipe index.\n");
        return;
    }

    // Editing the selected recipe
    printf("\nEditing recipe: %s\n", daftarResep[index].judul);
    printf("Current title: %s\n", daftarResep[index].judul);
    printf("Enter new title (leave empty to keep current): ");
    getchar(); // Consume the leftover newline
    char newTitle[50];
    fgets(newTitle, sizeof(newTitle), stdin);
    if (strlen(newTitle) > 1) {
        newTitle[strlen(newTitle) - 1] = '\0';
        strcpy(daftarResep[index].judul, newTitle);
    }

    printf("Current category: %s\n", daftarResep[index].kategori);
    printf("Enter new category (leave empty to keep current): ");
    char newCategory[20];
    fgets(newCategory, sizeof(newCategory), stdin);
    if (strlen(newCategory) > 1) {
        newCategory[strlen(newCategory) - 1] = '\0';
        strcpy(daftarResep[index].kategori, newCategory);
    }

	printf("Current Origin: %s\n", daftarResep[index].asalRecipe);
	printf("Enter new Origin (leave empty to keep current): ");
    char newOrigin[20];
    fgets(newOrigin, sizeof(newOrigin), stdin);
    if (strlen(newOrigin) > 1) {
        newOrigin[strlen(newOrigin) - 1] = '\0';
        strcpy(daftarResep[index].asalRecipe, newOrigin);
    }
    printf("Current ingredients: %s\n", daftarResep[index].bahan);
    printf("Enter new ingredients (leave empty to keep current): ");
    char newBahan[MAX_BAHAN];
    fgets(newBahan, sizeof(newBahan), stdin);
    if (strlen(newBahan) > 1) {
        newBahan[strlen(newBahan) - 1] = '\0';
        strcpy(daftarResep[index].bahan, newBahan);
    }

    printf("Current utensils: %s\n", daftarResep[index].alat);
    printf("Enter new utensils (leave empty to keep current): ");
    char newAlat[MAX_ALAT];
    fgets(newAlat, sizeof(newAlat), stdin);
    if (strlen(newAlat) > 1) {
        newAlat[strlen(newAlat) - 1] = '\0';
        strcpy(daftarResep[index].alat, newAlat);
    }

    printf("Current steps: %s\n", daftarResep[index].langkah);
    printf("Enter new steps (leave empty to keep current): ");
    char newLangkah[MAX_LANGKAH];
    fgets(newLangkah, sizeof(newLangkah), stdin);
    if (strlen(newLangkah) > 1) {
        newLangkah[strlen(newLangkah) - 1] = '\0';
        strcpy(daftarResep[index].langkah, newLangkah);
    }

    printf("Current calories: %d\n", daftarResep[index].kalori);
    printf("Enter new calories (leave empty to keep current): ");
    char newKaloriStr[10];
    fgets(newKaloriStr, sizeof(newKaloriStr), stdin);
    if (strlen(newKaloriStr) > 1) {
        daftarResep[index].kalori = atoi(newKaloriStr);
    }

    printf("Current cooking time: %d minutes\n", daftarResep[index].waktuMemasak);
    printf("Enter new cooking time (leave empty to keep current): ");
    char newWaktuStr[10];
    fgets(newWaktuStr, sizeof(newWaktuStr), stdin);
    if (strlen(newWaktuStr) > 1) {
        daftarResep[index].waktuMemasak = atoi(newWaktuStr);
    }

    printf("Current creator: %s\n", daftarResep[index].creator);
    printf("Enter new creator name (leave empty to keep current): ");
    char newCreator[50];
    fgets(newCreator, sizeof(newCreator), stdin);
    if (strlen(newCreator) > 1) {
        newCreator[strlen(newCreator) - 1] = '\0';
        strcpy(daftarResep[index].creator, newCreator);
    }

    // Save the updated list to file (overwrite the old file)
    simpanResepKeFileOverwrite("fancyrecipe.txt");

    printf("\nRecipe updated successfully and saved to 'fancyrecipe.txt'.\n");

    // Reload recipes from file
    ambilResepDariFile();

    // Display the updated recipes
    printf("\nUpdated Recipes List:\n");
    for (int i = 0; i < totalResep; i++) {
        printf("\nDish Name: %s\n", daftarResep[i].judul);
        printf("Category: %s\n", daftarResep[i].kategori);
        printf("Origin: %s\n", daftarResep[i].asalRecipe);
        printf("Ingredients: %s\n", daftarResep[i].bahan);
        printf("Utensils: %s\n", daftarResep[i].alat);
        printf("Steps: %s\n", daftarResep[i].langkah);
        printf("Calories: %d kcal\n", daftarResep[i].kalori);
        printf("Cooking Time: %d minutes\n", daftarResep[i].waktuMemasak);
        printf("Creator: %s\n", daftarResep[i].creator);
        printf("----------------------------\n");
    }
}


void tampilkanResepnya() {
    if (totalResep == 0) {
        printf("No recipes available.\n");
        return;
    }

    // Display list of recipe titles
    printf("\n=== Recipe List ===\n");
    for (int i = 0; i < totalResep; i++) {
        printf("%d. %s\n", i + 1, daftarResep[i].judul);
    }

    // Prompt user to choose a recipe
    int choice;
    char proceed;
    do {
        printf("\nSelect a recipe number to view details (1 - %d): ", totalResep);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear buffer
            continue;
        }

        if (choice < 1 || choice > totalResep) {
            printf("Invalid choice. Please select a number between 1 and %d.\n", totalResep);
        } else {
            break; // Valid input
        }
    } while (1);

    choice--; // Convert to 0-based index

    // Display details of the chosen recipe
    printf("\n%s=== Recipe Details ===%s\n", ungu, reset);
    printf("%sTitle: %s%s\n", hijaupistachio, reset, daftarResep[choice].judul);
    printf("%sCategory: %s%s\n", hijautosca, reset, daftarResep[choice].kategori);
    printf("%sOrigin: %s%s\n", birumuda, reset, daftarResep[choice].asalRecipe);

    // Split and display ingredients using strtok
    printf("%sIngredients:%s\n", magenta, reset);
    char ingredientsCopy[MAX_BAHAN];
    strncpy(ingredientsCopy, daftarResep[choice].bahan, MAX_BAHAN - 1);
    ingredientsCopy[MAX_BAHAN - 1] = '\0';

    char *token = strtok(ingredientsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    // Split and display utensils using strtok
    printf("%sUtensils:%s\n", pinkneon, reset);
    char utensilsCopy[MAX_ALAT];
    strncpy(utensilsCopy, daftarResep[choice].alat, MAX_ALAT - 1);
    utensilsCopy[MAX_ALAT - 1] = '\0';

    token = strtok(utensilsCopy, "\n");
    while (token != NULL) {
        printf("> %s\n", token);
        token = strtok(NULL, "\n");
    }

    printf("%sSteps:%s\n", unguviolet, reset);
    char stepsCopy[MAX_LANGKAH];
    strncpy(stepsCopy, daftarResep[choice].langkah, MAX_LANGKAH - 1);
    stepsCopy[MAX_LANGKAH - 1] = '\0';

    token = strtok(stepsCopy, "\n");
    while (token != NULL) {
    printf("> %s\n", token);
    token = strtok(NULL, "\n");
    }

    printf("%sCalorie       : %d kcal%s\n", hijaupistachio, daftarResep[choice].kalori, reset);
    printf("%sDuration      : %d minutes%s\n", hijautosca, daftarResep[choice].waktuMemasak, reset);
    printf("%sCreator       : %s%s\n", birumuda, daftarResep[choice].creator, reset);

    // Validation for viewing another recipe or exiting
    do {
        printf("\nWould you like to view another recipe? (y/n): ");
        scanf(" %c", &proceed); // Space before %c to ignore leftover newline
        if (proceed == 'y' || proceed == 'Y') {
            tampilkanResepnya(); // Recursive call to view another recipe
            break;
        } else if (proceed == 'n' || proceed == 'N') {
            //printf("Thank you for using the application.\n");
            break;
        } else {
            printf("Invalid input. Please enter 'y' to continue or 'n' to exit.\n");
        }
    } while (1);
}

void hapusResep() {
    if (totalResep == 0) {
        printf("\nNo recipes available to delete.\n");
        return;
    }

    printf("\nAvailable Recipes:\n");
    for (int i = 0; i < totalResep; i++) {
        printf("%d. %s (Category: %s, Creator: %s)\n", i + 1, daftarResep[i].judul, daftarResep[i].kategori, daftarResep[i].creator);
    }

    int pilihan;
    printf("\nEnter the number of the recipe you want to delete: ");
    scanf("%d", &pilihan);

    if (pilihan < 1 || pilihan > totalResep) {
        printf("\nInvalid choice. No recipe deleted.\n");
        return;
    }

    pilihan--; // Convert to 0-based index

    printf("\nAre you sure you want to delete '%s' by %s? (y/n): ", daftarResep[pilihan].judul, daftarResep[pilihan].creator);
    char konfirmasi;
    getchar(); // Clear newline from buffer
    scanf("%c", &konfirmasi);

    // Validasi input konfirmasi
    while (konfirmasi != 'y' && konfirmasi != 'Y' && konfirmasi != 'n' && konfirmasi != 'N') {
        printf("\nYour input is invalid. Please enter 'y' for yes or 'n' for no: ");
        getchar(); // Clear newline from buffer
        scanf("%c", &konfirmasi);
    }

    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        // Geser elemen setelahnya untuk menghapus
        for (int i = pilihan; i < totalResep - 1; i++) {
            daftarResep[i] = daftarResep[i + 1];
        }
        totalResep--; // Kurangi total resep

        printf("\nRecipe successfully deleted.\n");

        // Perbarui file
        FILE *file = fopen("fancyrecipe.txt", "w");
        if (file == NULL) {
            printf("Error: Cannot update file.\n");
            return;
        }
        for (int i = 0; i < totalResep; i++) {
            fprintf(file, "%s;%s;%s;%s;%s;%s;%d;%d;%s\n", 
                    daftarResep[i].judul, 
                    daftarResep[i].kategori, 
                    daftarResep[i].asalRecipe,
                    daftarResep[i].bahan, 
                    daftarResep[i].alat, 
                    daftarResep[i].langkah, 
                    daftarResep[i].kalori,
                    daftarResep[i].waktuMemasak,
                    daftarResep[i].creator);
        }
        fclose(file);

    } else {
        printf("\nDeletion canceled.\n");
    }
}

void cariBerdasarkanCreator() {
    char creatorDicari[50];
    printf("Enter the creator's name you want to search: ");
    scanf(" %[^\n]s", creatorDicari);

    // Ubah creatorDicari menjadi huruf kecil
    for(int i = 0; i < strlen(creatorDicari); i++) {
        creatorDicari[i] = tolower(creatorDicari[i]);
    }

    printf("\nRecipes created by '%s':\n", creatorDicari);
    int ditemukan = 0;
    for (int i = 0; i < totalResep; i++) {
        char creator[MAX_BAHAN];
        strcpy(creator, daftarResep[i].creator); // Salin nama creator ke variabel baru
        // Ubah nama creator menjadi huruf kecil
        for(int j = 0; j < strlen(creator); j++) {
            creator[j] = tolower(creator[j]);
        }
        // Cek apakah nama creator yang dicari ada dalam daftar creator resep
        if (strstr(creator, creatorDicari) != NULL) {
            printf("\nRecipe %d:\n", i + 1);
            printf("Dish Name: %s\n", daftarResep[i].judul);
            printf("Category: %s\n", daftarResep[i].kategori);
            printf("Origin: %s\n", daftarResep[i].asalRecipe);
            printf("Ingredients:\n%s", daftarResep[i].bahan);
            printf("Utensils:\n%s", daftarResep[i].alat);
            printf("Steps:\n%s\n", daftarResep[i].langkah);
            printf("Calories: %d kcal\n", daftarResep[i].kalori);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("There is no recipe created by that creator.\n");
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int getMenuChoice() {
    int choice;
    char input[10];
    
    while (1) {
        printf("Enter Your Choice (1 - 8): ");
        fgets(input, sizeof(input), stdin);

        char *newline = strchr(input, '\n');
        if (newline) {
            *newline = '\0';
        } else {
            // Jika newline tidak ditemukan, buffer penuh, jadi bersihkan buffer
            clearInputBuffer();
        }

        // Validasi input
        if (sscanf(input, "%d", &choice) != 1) {
            printf("Your choice is invalid! Please enter a number (1 - 8).\n\n");
            //continue;
        } else if (choice < 1 || choice > 8) {
            printf("Your choice is invalid! Please enter a number (1 - 8).\n\n");
            continue;
        } else{
        	return choice;
		}
        
    }
}


int main() {
    char user[10];
    char lanjutProgram;

    
    printf("\t\t%s__          __  _______   __        _______   _______    __         __    ______\n", biruneon);
    printf("\t\t\\ \\        / / |  ____|  | |       | _____|  |  ___  |  |   \\     /   |  |  ____|\n");
    printf(" \t\t \\ \\      / /  | |____   | |       | |       | |   | |  | |\\ \\   / /| |  | |____\n");
    printf("\t\t  \\ \\ /\\ / /   |  ____|  | |       | |       | |   | |  | | \\ \\ / / | |  |  ____|\n");
    printf("\t\t   \\ V  V /    | |____   | |_____  | |____   | |___| |  | |  \\ V /  | |  | |____\n");
    printf("\t\t    \\_/\\_/     |______|  |_______| |______|  |_______|  |_|   \\_/   |_|  |______|\n%s", reset);
    printf("\n");
	printf("%s\t\t\t\t      .--.%s       %s_______   _______%s           %s.--.\n", kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t     | o_o|%s     %s|__   __| |  ___  |%s         %s|o_o | \n", kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t     | \\_:|%s        %s| |    | |   | |%s         %s|:_/ | \n", kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t    //    \\\\%s       %s| |    | |   | |%s        %s//   \\ \\ \n", kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t   ( |     |)%s      %s| |    | |   | |%s       %s(|     | )\n",kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t   /`\\_   _/`\\%s     %s| |    | |___| |%s      %s/'\\_   _/`\\\n",kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("%s\t\t\t\t   \\___)=(___/%s     %s|_|    |_______|%s      %s\\___)=(___/\n", kuningneon, reset, hijauneon, reset, kuningneon, reset);
    printf("\n");
    printf("\t%s  _______   _______    __      __    _______ __     __        _____    ______  ______   __  _____    ______\n", merahneon);
    printf("\t |  ____|  |  ___  |  |   \\   | |  |  _____| \\ \\   / /       |  __ \\  | ____| | _____| | | |  __ \\  |  ____|\n");
    printf("\t | |____   | |   | |  | |\\ \\  | |  | |        \\ \\ / /        | |__) | | |____ | |      | | | |__) | | |____\n");
    printf("\t |  ____|  | |___| |  | | \\ \\ | |  | |          | |          |   __/  | ____| | |      | | |  ___/  |  ____|\n");
    printf("\t | |       | |   | |  | |  \\ \\| |  | |_____     | |          | | \\ \\  | |____ | |____  | | | |      | |____\n");
    printf("\t |_|       |_|   |_|  |_|   \\___|  |_______|    |_|          |_|  \\_\\ |_____| |______| |_| |_|      |______|\n%s", reset);
    printf("\n");


//    getchar();

 	const char*text = "Click Enter To Start";
    int terminalWidth = 100;
    int textLength = strlen(text);
    int padding = (terminalWidth - textLength) / 2;

//    for (int i = 0; i < padding; i++) {
//        printf(" ");
//    }

    printf("\t\t\t\t\t\t%s", text);
    getchar();

	clearScreen();	
	
	do {
	clearScreen();
	printf("\n\n\n\n");
	const char *text2 = "\t\tAre you a Creator or a User?:  \n";
    int terminalWidth2 = 100;
    int textLength2 = strlen(text2);
    int padding2 = (terminalWidth2 - textLength2) / 2;

    for (int i = 0; i < padding2; i++) {
        printf(" ");
    }
    
    for(int i = 0 ; i < textLength2 ; i++){
    	printf("%c", text2[i]);
    	//  Sleep(20);
	}
    
    int terminalWidth3 = 100;
    int inputPadding = (terminalWidth3 + 18) / 2;
    
	printf("\n");
	
    for (int i = 0; i < inputPadding; i++) {
        printf(" ");
    }
    
    scanf("%s",user);

    getchar();
		//menu creator
        if (strcmp(user, "Creator") == 0 || strcmp(user, "creator") == 0) {
            printf("\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading . . .");
            //  Sleep(2500);
            clearScreen();
            int creator_choice;
            char creator_choice_2[10];
            char lanjut;
			char lanjutpilih;
            printf("\t\t\t\t\t\t\tWelcome, Creator!\n\n", "");
            
            do {
            	do{
            		printf("\t\t\t\t\t%s=======================================================%s\n", merahneon, reset);
            		printf("\t\t\t\t\t%s||%s\tWhat kind of recipe do you want to make?     %s||%s\n", merahneon, reset, merahneon, reset);
            		printf("\t\t\t\t\t%s=======================================================%s\n",merahneon, reset);
		    		printf("\t\t\t\t\t%s||%s\t     1. Appetizer\t\t\t     %s||%s\n", merahneon, reset, merahneon, reset);
		    		printf("\t\t\t\t\t%s||%s\t     2. Maincourse\t\t\t%s     ||%s\n", merahneon, reset, merahneon, reset);
		    		printf("\t\t\t\t\t%s||%s\t     3. Dessert\t\t\t\t     %s||%s\n", merahneon, reset, merahneon,reset);
                    printf("\t\t\t\t\t%s||%s\t     4. Delete Recipe\t\t\t     %s||%s\n", merahneon, reset, merahneon, reset);
                    printf("\t\t\t\t\t%s||%s\t     5. Edit The Existing Recipe\t     %s||%s\n", merahneon, reset, merahneon, reset);
		    		printf("\t\t\t\t\t%s=======================================================%s\n", merahneon, reset);
		    		printf("\n\nInput (Appetizer / Maincourse / Dessert / Delete / Edit): ");
		    		scanf("%s", creator_choice_2);
                    
                    getchar();
		    		
		    		if (strcmp(creator_choice_2, "Appetizer") == 0 || 
       					strcmp(creator_choice_2, "appetizer") == 0 || 
				        strcmp(creator_choice_2, "Maincourse") == 0 || 
				        strcmp(creator_choice_2, "maincourse") == 0 || 
				        strcmp(creator_choice_2, "Dessert") == 0 || 
				        strcmp(creator_choice_2, "dessert") == 0 ||
                        strcmp(creator_choice_2, "Delete") == 0||
                        strcmp(creator_choice_2, "delete") == 0||
                        strcmp(creator_choice_2, "edit") == 0 ||
                        strcmp(creator_choice_2, "Edit") == 0){
						break;
					}else{
						printf("Invalid input. Please input a valid answer.\n");
					}
				}while(1);
		    
		
		    if (strcmp(creator_choice_2, "Appetizer") == 0 || strcmp(creator_choice_2, "appetizer") == 0) {
		        Resep resepBaru;
		        strcpy(resepBaru.kategori, "Appetizer");
		        do {
		            printf("\nEnter the name of your Appetizer: ");
		            scanf(" %[^\n]s", resepBaru.judul);

                    getchar();

                    printf("\nEnter your name as the creator: ");
                    scanf(" %[^\n]s", resepBaru.creator);

                    getchar();
					
					do{
						printf("\nEnter the origin of your recipe [Asian, Eastern, Western]:  ");
                    	scanf(" %[^\n]s", resepBaru.asalRecipe);
						if (strcmp(resepBaru.asalRecipe, "asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "western") == 0 ||
							strcmp(resepBaru.asalRecipe, "Asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Western") == 0) {
				            break; 
				        } else {
				            printf("Invalid input. Please enter 'Asian', 'Eastern', or 'Western'.\n");
				        }
					}while(1);

                    getchar();
						
		            printf("\nEnter the ingredients needed (enter 'End' to end the input):\n");
		            char bahan[MAX_BAHAN * 100] = "";
		            char inputBahan[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputBahan);
		                if (strcmp(inputBahan, "End") == 0 || strcmp(inputBahan, "end") == 0) break;
		                strcat(bahan, inputBahan);
		                strcat(bahan, "\n");
		            }
		            strcpy(resepBaru.bahan, bahan);

                    getchar();
		
		            printf("\nEnter the utensils needed (enter 'End' to end the input):\n");
		            char alat[MAX_BAHAN * 100] = "";
		            char inputAlat[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputAlat);
		                if (strcmp(inputAlat, "End") == 0 || strcmp(inputAlat, "end") == 0) break;
		                strcat(alat, inputAlat);
		                strcat(alat, "\n");
		            }
		            strcpy(resepBaru.alat, alat);

                    getchar();
		
		            printf("\nEnter the steps (enter 'End' to end the input):\n");
		            char langkah[MAX_LANGKAH] = "";
		            char inputLangkah[200];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputLangkah);
		                if (strcmp(inputLangkah, "End") == 0 || strcmp(inputLangkah, "end") == 0) break;
		                strcat(langkah, inputLangkah);
		                strcat(langkah, "\n");
		            }
		            strcpy(resepBaru.langkah, langkah);

                    getchar();

                    printf("\nEnter the amount of cooking time (in minutes, must be a multiple of 5): ");
                    while (1) {
                        scanf("%d", &resepBaru.waktuMemasak);
                        if (resepBaru.waktuMemasak % 5 == 0) {
                            break; // Valid input, exit the loop
                        } else {
                            printf("Invalid input. Please enter a time that is a multiple of 5: ");
                        }
                    }
                    
                    getchar();

		            printf("\nEnter the amount of calories (kcal): ");
		            scanf("%d", &resepBaru.kalori);

                    getchar();
		
		            if (totalResep < MAX_RESEP) {
		                daftarResep[totalResep++] = resepBaru;
		                //printf("\nRecipe successfully added!\n");
		                simpanResepKeFile();
		            } else {
		                printf("\nStorage capacity full!\n");
		            }
		
		            printf("\nDo you want to add another Appetizer recipe? (y/n): ");
		            scanf(" %c", &lanjut);

                   
		            
		            if(lanjut == 'n' || lanjut == 'N'){
        				break;
			    	}else if (lanjut == 'y' || lanjut == 'Y'){
			    		//clearScreen();
						continue;
			    	}else if(lanjut != 'n' || lanjut != 'N' || lanjut != 'y' || lanjut != 'Y'){
			    		printf("\nYour input is invalid. Regardless, you will now be directed to the next question.\n");
			    		break;
					}
		        } while (lanjut == 'y' || lanjut == 'Y');

                getchar();
		
		    } else if (strcmp(creator_choice_2, "Maincourse") == 0 || strcmp(creator_choice_2, "maincourse") == 0) {
		        Resep resepBaru;
		        strcpy(resepBaru.kategori, "Maincourse");
		        do {
		            printf("\nEnter the name of your Maincourse: ");
		            scanf(" %[^\n]s", resepBaru.judul);

                    getchar();

                    printf("\nEnter your name as the creator: ");
                    scanf(" %[^\n]s", resepBaru.creator);

                    getchar();

					do{
						printf("\nEnter the origin of your recipe [Asian, Eastern, Western]:  ");
                    	scanf(" %[^\n]s", resepBaru.asalRecipe);
						if (strcmp(resepBaru.asalRecipe, "asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "western") == 0 ||
							strcmp(resepBaru.asalRecipe, "Asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Western") == 0) {
				            break; 
				        } else {
				            printf("Invalid input. Please enter 'Asian', 'Eastern', or 'Western'.\n");
				        }
					}while(1);

                    getchar();
					
		            printf("\nEnter the ingredients needed (enter 'End' to end the input):\n");
		            char bahan[MAX_BAHAN * 100] = "";
		            char inputBahan[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputBahan);
		                if (strcmp(inputBahan, "End") == 0 || strcmp(inputBahan, "end") == 0) break;
		                strcat(bahan, inputBahan);
		                strcat(bahan, "\n");
		            }
		            strcpy(resepBaru.bahan, bahan);

                    getchar();
		
		            printf("\nEnter the utensils needed (enter 'End' to end the input):\n");
		            char alat[MAX_BAHAN * 100] = "";
		            char inputAlat[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputAlat);
		                if (strcmp(inputAlat, "End") == 0 || strcmp(inputAlat, "end") == 0) break;
		                strcat(alat, inputAlat);
		                strcat(alat, "\n");
		            }
		            strcpy(resepBaru.alat, alat);

                    getchar();
		
		            printf("\nEnter the steps (enter 'End' to end the input):\n");
		            char langkah[MAX_LANGKAH] = "";
		            char inputLangkah[200];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputLangkah);
		                if (strcmp(inputLangkah, "End") == 0 || strcmp(inputLangkah, "end") == 0) break;
		                strcat(langkah, inputLangkah);
		                strcat(langkah, "\n");
		            }
		            strcpy(resepBaru.langkah, langkah);

                    getchar();

                    printf("\nEnter the amount of cooking time (in minutes, must be a multiple of 5): ");
                    while (1) {
                        scanf("%d", &resepBaru.waktuMemasak);
                        if (resepBaru.waktuMemasak % 5 == 0) {
                            break; // Valid input, exit the loop
                        } else {
                            printf("Invalid input. Please enter a time that is a multiple of 5: ");
                        }
                    }

                    getchar();
		
		            printf("\nEnter the amount of calories (kcal): ");
		            scanf("%d", &resepBaru.kalori);

                    getchar();
		
		            if (totalResep < MAX_RESEP) {
		                daftarResep[totalResep++] = resepBaru;
		                //printf("\nRecipe successfully added!\n");
		                simpanResepKeFile();
		            } else {
		                printf("\nStorage capacity full!\n");
		            }

                    getchar();
		
		            printf("\nDo you want to add another Maincourse recipe? (y/n): ");
		            scanf(" %c", &lanjut);

		            if(lanjut == 'n' || lanjut == 'N'){
        				break;
			    	}else if (lanjut == 'y' || lanjut == 'Y'){
			    		clearScreen();
						continue;
			    	}else if(lanjut != 'n' || lanjut != 'N' || lanjut != 'y' || lanjut != 'Y'){
			    		printf("\nYour input is invalid. Regardless, you will now be directed to the next question.\n");
			    		break;
					}
					
		        } while (lanjut == 'y' || lanjut == 'Y');

                getchar();
		
		    } else if (strcmp(creator_choice_2, "Dessert") == 0 || strcmp(creator_choice_2, "dessert") == 0) {
		        Resep resepBaru;
		        strcpy(resepBaru.kategori, "Dessert");
		        do {
		            printf("\nEnter the name of your Dessert: ");
		            scanf(" %[^\n]s", resepBaru.judul);

                    getchar();

                    printf("\nEnter your name as the creator: ");
                    scanf(" %[^\n]s", resepBaru.creator);

                    getchar();

					do{
						printf("\nEnter the origin of your recipe [Asian, Eastern, Western]:  ");
                    	scanf(" %[^\n]s", resepBaru.asalRecipe);
						if (strcmp(resepBaru.asalRecipe, "asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "western") == 0 ||
							strcmp(resepBaru.asalRecipe, "Asian") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Eastern") == 0 || 
				            strcmp(resepBaru.asalRecipe, "Western") == 0) {
				            break; 
				        } else {
				            printf("Invalid input. Please enter 'Asian', 'Eastern', or 'Western'.\n");
				        }
					}while(1);

                    getchar();

		            printf("\nEnter the ingredients needed (enter 'End' to end the input):\n");
		            char bahan[MAX_BAHAN * 10] = "";
		            char inputBahan[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputBahan);
		                if (strcmp(inputBahan, "End") == 0 || strcmp(inputBahan, "end") == 0) break;
		                strcat(bahan, inputBahan);
		                strcat(bahan, "\n");
		            }
		            strcpy(resepBaru.bahan, bahan);

		
		            printf("\nEnter the utensils needed (enter 'End' to end the input):\n");
		            char alat[MAX_BAHAN * 10] = "";
		            char inputAlat[100];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputAlat);
		                if (strcmp(inputAlat, "End") == 0 || strcmp(inputAlat, "end") == 0) break;
		                strcat(alat, inputAlat);
		                strcat(alat, "\n");
		            }
		            strcpy(resepBaru.alat, alat);

		
		            printf("\nEnter the steps (enter 'End' to end the input):\n");
		            char langkah[MAX_LANGKAH] = "";
		            char inputLangkah[200];
		            while (1) {
		                printf("> ");
		                scanf(" %[^\n]s", inputLangkah);
		                if (strcmp(inputLangkah, "End") == 0 || strcmp(inputLangkah, "end") == 0) break;
		                strcat(langkah, inputLangkah);
		                strcat(langkah, "\n");
		            }
		            strcpy(resepBaru.langkah, langkah);


                    printf("\nEnter the amount of cooking time (in minutes, must be a multiple of 5): ");
                    while (1) {
                        scanf("%d", &resepBaru.waktuMemasak);
                        if (resepBaru.waktuMemasak % 5 == 0) {
                            break; 
                        } else {
                            printf("Invalid input. Please enter a time that is a multiple of 5: ");
                        }
                    }
		
		            printf("\nEnter the amount of calories (kcal): ");
		            scanf("%d", &resepBaru.kalori);
		
		            if (totalResep < MAX_RESEP) {
		                daftarResep[totalResep++] = resepBaru;
		                printf("\nRecipe successfully added!\n");
		                simpanResepKeFile();
		            } else {
		                printf("\nStorage capacity full!\n");
		            }


		            printf("\nDo you want to add another Dessert recipe? (y/n): ");
		            scanf(" %c", &lanjut);
		            if(lanjut == 'n' || lanjut == 'N'){
        				break;
			    	}else if (lanjut == 'y' || lanjut == 'Y'){
			    		//clearScreen();
						continue;
			    	}else if(lanjut != 'n' || lanjut != 'N' || lanjut != 'y' || lanjut != 'Y'){
			    		printf("\nYour input is invalid. Regardless, you will now be directed to the next question.\n");
			    		break;
					}
		        } while (lanjut == 'y' || lanjut == 'Y');
		    } else if (strcmp(creator_choice_2, "Delete") == 0 || strcmp(creator_choice_2, "delete") == 0){
		    	ambilResepDariFile();
				hapusResep();
			} else if (strcmp(creator_choice_2, "edit") ==0 || strcmp(creator_choice_2, "Edit") == 0 ){
				ambilResepDariFile();
				editResep();
			}
//            getchar();
		    
		    printf("\nDo you want to add another recipe? (y/n): ");
		    scanf(" %c", &lanjutpilih);
		    if(lanjutpilih == 'n' || lanjutpilih == 'N'){
        		break;
			}else if (lanjutpilih == 'y' || lanjutpilih == 'Y'){
				clearScreen();
				continue;
			}else if(lanjutpilih != 'n' && lanjutpilih != 'N' && lanjutpilih != 'y' && lanjutpilih != 'Y'){
				printf("\nYour input is invalid. Regardless, you will now be directed to the next question.\n");
			    break;
			}
					    
		} while (lanjutpilih == 'y' || lanjutpilih == 'Y');
        getchar();

        //menu user    
        } else if (strcmp(user, "User") == 0 || strcmp(user, "user") == 0) {
            printf("\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading . . .");
            //  Sleep(2500);
            clearScreen();
            int user_choice;
            int choicebycategory;
            char lanjutPilih2;
            do{
            printf("\t\t\t\t\t\t\tWelcome, User!\n\n", "");
	            printf("\t\t\t\t%s==========================================================%s\n", merahneon, reset);
	            printf("\t\t\t\t%s||%s\t\tChoose The Search Options:\t\t%s||%s\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s==========================================================%s\n", merahneon, reset);
	            printf("\t\t\t\t%s||%s1. Show All Recipe\t\t\t\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s2. Select recipes by category\t\t\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s3. Search The Recipe Based On The Main Ingridients\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s4. Search The Recipe Based On Calories\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s5. Search The Recipe Based On Origin\t\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s6. Search The Recipe Based On Cooking Time\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s7. Search The Recipe Based On Creator\t\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s||%s8. Recipe Recomendations\t\t\t\t%s||\n", merahneon, reset, merahneon, reset);
	            printf("\t\t\t\t%s==========================================================%s\n", merahneon, reset);
	            printf("\n\n");

				user_choice = getMenuChoice();
				
	            switch (user_choice) {
	                case 1:
	                    ambilResepDariFile();
	                    tampilkanResepnya();
	                    break;
	                case 2:
	                	
	                do{
	                printf("Choose a recipe based on:\n");
	                printf("1. Appetizer\n");
	                printf("2. Maincourse\n");
	                printf("3. Dessert\n");
	                printf("Enter your choice (1 - 3) : ");
	                scanf("%d", &choicebycategory);
	                
			    		if (choicebycategory == 1 || choicebycategory == 2 || choicebycategory == 3){
							break;
						}else{
							printf("Invalid input. Please input a valid answer.\n");
						}	                	
					}while (1);
                    getchar();
	                
	                switch(choicebycategory) {
	                    case 1:
	                        ambilResepDariFile();
	                        tampilkanResepAppetizer();
	                        break;
	                    case 2:
	                        ambilResepDariFile();
	                        tampilkanResepMaincourse();
	                        break;
	                    case 3:
	                        ambilResepDariFile();
	                        tampilkanResepDessert();
	                        break;
	                    default:
	                        printf("Invalid input.\n");
	                        break;
	                }
	                break;
	                case 3:
	                    ambilResepDariFile();
	                    cariBerdasarkanBahan();
	                    break;
	                case 4:
	                    ambilResepDariFile();
	                    cariBerdasarkanKalori();
	                    break;
	                case 5:
	                    ambilResepDariFile();
	                    tampilkanResepBerdasarkanAsal(); 
	                break;
	                case 6:
	                    ambilResepDariFile();
	                    cariBerdasarkanWaktu();
	                    break;
	                case 7:
	                    ambilResepDariFile();
	                    cariBerdasarkanCreator();
	                break;
	                case 8: {
	                ambilResepDariFile();
	                int jumlahRekomendasi;
	                printf("How many recipe recommendations would you like to see (1-5)? ");
	                scanf("%d", &jumlahRekomendasi);
	                
	                // Validasi input
	                if (jumlahRekomendasi < 1 || jumlahRekomendasi > 5) {
	                    printf("Invalid input. Please enter a number between 1 and 5.\n");
	                } else {
	                    rekomendasiResep(jumlahRekomendasi);
	                }
	                break;
	            }
	                
	                default:
	                    printf("Invalid input.\n");
	            }
	            
		        printf("\nDo you want to search another recipe? (y/n) : ");
		        scanf(" %c", &lanjutPilih2);
		        getchar();
		        
		        if(lanjutPilih2 == 'n' || lanjutPilih2 == 'N'){
		        	break;
		    	}else if (lanjutPilih2 == 'y' || lanjutPilih2 == 'Y'){
		    		clearScreen();
					continue;
		    	}else if(lanjutPilih2 != 'n' && lanjutPilih2 != 'N' && lanjutPilih2 != 'y' && lanjutPilih2 != 'Y'){
		    		printf("\nYour input is invalid. Regardless, you will now be directed to the next question.\n");
		    		break;
				}

			}while(lanjutPilih2 == 'y' || lanjutPilih2 == 'Y');

            getchar();

        } else {
            printf("\nInvalid input. Please enter 'Creator' or 'User'.\n");
        }

        printf("\n\nDo you want to go back to the main menu? (y/n): ");
        scanf(" %c", &lanjutProgram);
        if(lanjutProgram == 'n' || lanjutProgram == 'N'){
        	break;
    	}else if (lanjutProgram == 'y' || lanjutProgram == 'Y'){
    		clearScreen();
			continue;
    	}else if(lanjutProgram != 'n' && lanjutProgram != 'N' && lanjutProgram != 'y' && lanjutProgram != 'Y'){
    		printf("\nYour input is invalid. Regardless, you will now be signed off from the program.\n");
    		break;
		}
    } while (lanjutProgram == 'y' || lanjutProgram == 'y' || lanjutProgram == 'Y');

    printf("\nThank you for using Fancy Recipe. See you later!\n");
    return 0;
}
