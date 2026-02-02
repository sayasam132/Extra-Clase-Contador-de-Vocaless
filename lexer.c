#include <stdio.h>
#include <stdlib.h>
#include <regex.h>
#include <string.h>

void analizar_archivo(const char *nombre_archivo) {
    FILE *archivo;
    char caracter;
    int vocales = 0;
    int consonantes = 0;
    
    // Compilar expresiones
    regex_t regex_vocales, regex_letras;
    
    // La regla para vocales: [aeiouAEIOU]
    regcomp(&regex_vocales, "[aeiouAEIOU]", REG_EXTENDED);
    
    // La regla para letras: [a-zA-Z]
    regcomp(&regex_letras, "[a-zA-Z]", REG_EXTENDED);
    
    // Forma de abrir archivo
    archivo = fopen(nombre_archivo, "r");
    //si no es error
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo '%s'\n", nombre_archivo);
        exit(1);
    }
    
    // Leer carácter por carácter
    while ((caracter = fgetc(archivo)) != EOF) {
        char str[2] = {caracter, '\0'};
        
        // Primera regla: verificar si es vocal (tiene precedencia)
        if (regexec(&regex_vocales, str, 0, NULL, 0) == 0) {
            vocales++;
        }
        // Segunda regla: verificar si es letra (consonante)
        else if (regexec(&regex_letras, str, 0, NULL, 0) == 0) {
            consonantes++;
        }
        // Si no coincide con ninguna regla, se ignora
    }
    
    fclose(archivo);
    
    regfree(&regex_vocales);
    regfree(&regex_letras);
    printf("Vocales: %d\n", vocales);
    printf("Consonantes: %d\n", consonantes);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <archivo_texto>\n", argv[0]);
        printf("Ejemplo: %s entrada.txt\n", argv[0]);
        return 1;
    }
    
    analizar_archivo(argv[1]);
    
    return 0;
}
