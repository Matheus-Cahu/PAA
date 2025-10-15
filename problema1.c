#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
//O princípio da atividade é definir se é possível dividir uma sequência circular em seções de mesmo tamanho de forma a cada seção conter exatamente um elemento.
//Dessa proposta, temos dois princípios:
//1-Não pode haver seções sem elementos.
//2-Não podem haver seções com mais de um elemento.
//Como cada segmento deve ter exatamente UM, o número de segmentos é igual ao número de elementos.
//:. nSegmentos = nElementos
//:. tamanhoSegmentos = nTotal/nElementos
//e.g.: Uma sequência de 12 elementos totais e 3 selecionados possui segmentos de tamanho 12/3 = 4
//Entre dois elementos destacados, sempre haverá uma segmentação.
//Portanto o número mínimo de testes vai ser igual a menor distância entre dois pontos -> transformar o círculo em uma linha.
//Encontrar a menor distância e testar todas as combinações.
//Ao encontrar a menor distância, temos o "ponto de partida"

//Retorna a quantidade de pontos contidos dentro de um intervalo;

int contains(int array[], int ini, int fim, int pontos[], int p){
  int contidos=0;
  for(int i = ini; i<fim; i++){
    for(int j = 0; j<p; j++){
     if(array[i] == pontos[j])contidos++; 
    }
  }
  return contidos;
}

int possivel(int array[], int n, int tamanhoSegmento, int pontos[], int p){
  for(int i = 0; i<n; i = i+tamanhoSegmento){
  if(contains(array, i, i+tamanhoSegmento, pontos, p) != 1)return 0;
  }
  return 1;
}

int* deslocaArray(int array[], int n, int pos){
  // Aloca memória para o novo array no heap
  int* newArray = (int*)malloc(n * sizeof(int));
  if (newArray == NULL) {
    // Trata erro de alocação de memória
    return NULL;
  }
  
  // Copia os elementos a partir da posição 'pos'
  for(int i = pos; i < n; i++){
    newArray[i - pos] = array[i];
  }
  
  // Copia os elementos do início até 'pos'
  for(int i = 0; i < pos; i++){
    newArray[n - pos + i] = array[i];
  }
  
  return newArray;
}

void printArray(int array[],int n){
for(int i = 0; i<n; i++){
printf("%d ", array[i]);
}
}

int* atribuiArray(int n){
  // Aloca memória para o array no heap
  int* array = (int*)malloc(n * sizeof(int));
  if (array == NULL) {
    printf("Falha na alocação de memória!\n");
    exit(1);
  }
  
  for(int i = 0; i < n; i++){
    array[i] = i;
  }
  
  return array;
}

int main(){
  //primeiro atribuímos as variáveis
  int total, nSegmentos, tamSegmentos;
  scanf("%d %d", &total, &nSegmentos);
  tamSegmentos = total/nSegmentos;
  if(tamSegmentos == 1){
  printf("S");
  return 0;
  }
  int pontos[nSegmentos];
  
  for(int i = 0; i<nSegmentos; i++){
  scanf("%d", &pontos[i]);
  }

  int* arrayBase = atribuiArray(total);
//Com as variáveis atribuídas, buscamos agora a menor distância entre dois pontos;

 int menorDist = INT_MAX, primeiroPonto, segundoPonto;
    for(int i = 0; i < nSegmentos - 1; i++){
    int dist = pontos[i+1] - pontos[i];
    if(dist < menorDist){
      menorDist = dist;
      primeiroPonto = pontos[i];
      segundoPonto = pontos[i+1];
    }
  }

  int* arrayDeslocada = deslocaArray(arrayBase, total, primeiroPonto);
  //Número de verificações igual à menor distância;
  int deslocado = 0;
  while(possivel(arrayDeslocada, total, tamSegmentos, pontos, nSegmentos) == 0 && deslocado <= menorDist){
  arrayDeslocada = deslocaArray(arrayDeslocada, total, 1);
  deslocado++;
  }
  if(deslocado <= menorDist)printf("S");
  else printf("N");
  return 0;
}

