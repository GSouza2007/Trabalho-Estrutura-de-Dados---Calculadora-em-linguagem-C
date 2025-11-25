#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "expressao.h"

#define NUM_TESTES 9

int main() {
    Expressao testes[NUM_TESTES] = {
        {"3 4 + 5 *", "", 35.0},
        {"7 2 * 4 +", "", 18.0},
        {"8 5 2 4 + * +", "", 38.0},
        {"6 2 / 3 + 4 *", "", 24.0},
        {"9 5 2 8 * 4 + * +", "", 109.0},
        {"2 3 + log 5 /", "", 0.1397},
        {"10 log 3 ^ 2 +", "", 3.0},
        {"45 60 + 30 cos *", "", 90.9327},
        {"0.5 45 sen 2 ^ +", "", 1.0}
    };

    printf("===== Testes de expressões pós-fixas =====\n\n");

    for(int i = 0; i < NUM_TESTES; i++) {
        printf(">>> Teste %d <<<\n", i+1);
        strcpy(testes[i].inFixa, getFormaInFixa(testes[i].posFixa));
        float valorCalculado = getValorPosFixa(testes[i].posFixa);

        printf("Pos-Fixa......: %s\n", testes[i].posFixa);
        printf("In-Fixa Gerada: %s\n", testes[i].inFixa);
        printf("Valor Calculado: %.4f\n", valorCalculado);
        printf("Valor Esperado : %.4f\n", testes[i].Valor);
        printf("Diferença      : %.6f\n", fabs(valorCalculado - testes[i].Valor));

        if(testes[i].inFixa) free(testes[i].inFixa);
        printf("-----------------------------------------\n\n");
    }

    printf("Todos os testes finalizados!\n");
    return 0;
}
