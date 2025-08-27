#include <stdio.h>
#include <string.h>
#include <ctype.h>

int validarCPF(const char *cpf) {
    int numeros[11], i, soma, resto;

    // Remover caracteres que não são números
    int j = 0;
    for (i = 0; cpf[i] != '\0'; i++) {
        if (isdigit(cpf[i])) {
            if (j < 11) numeros[j++] = cpf[i] - '0';
        }
    }
    if (j != 11) return 0; // tamanho inválido

    // Verifica se todos os dígitos são iguais
    int todosIguais = 1;
    for (i = 1; i < 11; i++) {
        if (numeros[i] != numeros[0]) {
            todosIguais = 0;
            break;
        }
    }
    if (todosIguais) return 0;

    // Cálculo do primeiro dígito
    soma = 0;
    for (i = 0; i < 9; i++) soma += numeros[i] * (10 - i);
    resto = (soma * 10) % 11;
    if (resto == 10) resto = 0;
    if (resto != numeros[9]) return 0;

    // Cálculo do segundo dígito
    soma = 0;
    for (i = 0; i < 10; i++) soma += numeros[i] * (11 - i);
    resto = (soma * 10) % 11;
    if (resto == 10) resto = 0;
    if (resto != numeros[10]) return 0;

    return 1; // CPF válido
}

int main() {
    char cpf[20];
    printf("Digite o CPF: ");
    scanf("%s", cpf);

    if (validarCPF(cpf))
        printf("CPF válido!\n");
    else
        printf("CPF inválido!\n");

    return 0;
}
