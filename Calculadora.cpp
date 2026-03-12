#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

// Custos de design -----------------------------------------------
const float preco_do_primer = 24.0;
const float preco_da_tinta = 10.0; // 20ml de tinta acrilica acrilex arredondado pra cima
const float preco_do_ml_da_tinta = preco_da_tinta/20; // o pacote de tinta tem 20ml
// ----------------------------------------------------------------

// Custos de Impressão --------------------------------------------
const float tarifa_energia_jp = 0.92;
const float preco_filamento = 100.0;
const float potencia_media_impressora3d = 50.0;
const float preco_da_grama_do_filamento = preco_filamento/1000;
const float custos_invisiveis = 3.0; // Consideramos a possibilidade de falha de producao + custo de vida util da impressora + manutencao da impressora
// ----------------------------------------------------------------

float calculadora_de_custo_de_tinta(float tamanho_total_da_peca){

    float custo_em_primer;
    float custo_em_tinta;

    if(tamanho_total_da_peca <= 20){
        custo_em_primer = preco_do_primer * 0.04; //  4% do primer utilizado;
        custo_em_tinta = 2 * preco_do_ml_da_tinta; // 2 é o valor em ml de tinta gasto em uma peça de 20g pra baixo
    }
    else if(tamanho_total_da_peca <= 30){
        custo_em_primer = preco_do_primer * 0.06; //  6% do primer utilizado;
        custo_em_tinta = 3 * preco_do_ml_da_tinta; // 6 é o valor em ml de tinta gasto em uma peça de 30g pra baixo
    }
    else if(tamanho_total_da_peca <= 40){
        custo_em_primer = preco_do_primer * 0.08; //  8% do primer utilizado;
        custo_em_tinta = 4 * preco_do_ml_da_tinta; // 8 é o valor em ml de tinta gasto em uma peça de 30g pra baixo
    }
    else if(tamanho_total_da_peca <= 50){
        custo_em_primer = preco_do_primer * 0.1; //  10% do primer utilizado;
        custo_em_tinta = 5 * preco_do_ml_da_tinta; // 10 é o valor em ml de tinta gasto em uma peça de 30g pra baixo
    }
    else{
        custo_em_primer = preco_do_primer * 0.2; // Não sei muito bem como precificar a partir daqui
        custo_em_tinta = 8 * preco_do_ml_da_tinta;
    }


    return custo_em_primer + custo_em_tinta;
}

int main(){

    while(1){
        SetConsoleOutputCP(CP_UTF8);
        cout << fixed << setprecision(2);

        int programa;

        float qtd_filamento_gasto;
        float qtd_horas_impressao;
        float custo_de_tinta;
        float custo_total;

        cout << "Digite a quantidade de horas de impressão:" << endl;
        cin >> qtd_horas_impressao;
        cout << "Digite a quantidade de filamento a ser gasto:" << endl;
        cin >> qtd_filamento_gasto;
        
        float custo_de_energia = ((potencia_media_impressora3d* qtd_horas_impressao)/1000) * tarifa_energia_jp;
        float custo_do_filamento = (qtd_filamento_gasto * preco_da_grama_do_filamento);

        
        custo_de_tinta = calculadora_de_custo_de_tinta(qtd_filamento_gasto / 2); // Este valor é dividido por 2, pq apenas a área externa será pintada, e o peso da área interna nn conta
        
        custo_total = custo_de_energia + custo_do_filamento + custo_de_tinta + custos_invisiveis;
        
        cout << "O custo da impressão com a tarifa de R$" << tarifa_energia_jp << " é de: R$" << custo_de_energia << " reais" << endl;
        cout << "O custo em filamento é de: R$" << custo_do_filamento << " reais" << endl;
        cout << "O custo aproximado em tinta é de: R$" << custo_de_tinta << " reais" << endl;

        cout << "O custo total da producao da peca ficou: " << custo_total << ", O valor ideal de venda seria: " << custo_total * 2 << endl;

        cout << "Digite 0 para sair do programa, ou pressione qualquer tecla para continuar." << endl;
        cin >> programa;

        if(programa == 0){
            break;
        }
    }
    return 0;
}