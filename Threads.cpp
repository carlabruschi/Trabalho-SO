/*												  UNIVERSIDADE FEDERAL DA GRANDE DOURADOS
												Faculdade de Ciencias Exatas e Tecnologias
													Curso de Engenharia da Computacao
												   Disciplina de Sistemas Operacionais
														Docente Marcos Paulo Moro
													 Discente Carla Rodrigues Bruschi
														 Semestre letivo 2022/2
																 2023

													Trabalho 1 de Sistemas Operacionais
									Implementação de um algoritmo de identificação de números primos
												em matrizes utilizando multithreading em C++.
	   */



#include <iostream>
#include <stdio.h>
#include <windows.h>
#include <time.h>
#include <stdlib.h>
#include <process.h>
#include <math.h>
#include <locale.h>

	   //structs usadas
typedef struct {
	int matrizlinha;
	int matrizcoluna;
	int seed;
	int submatrizlinha;
	int submatrizcoluna;
	int numthreads;

}valores;

typedef struct {
	int id;
	int cont;
	bool parada;
}thrd;

typedef struct {
	int iniciolinha;
	int iniciocoluna;
	int fimlinha;
	int fimcoluna;
	bool exe;
}submatriz;

typedef struct {
	int linha;
	int coluna;
}indice;

using namespace std;

//declaração das funções
void menu();
bool matrizgen(valores valoresmenu);
int exe(valores valoresmenu);
int tempo();
bool primo(int valor);
void atrsub(thrd th);
int subm(valores valoresmenu);
int busca(int m);
void limpar();

//declaração das variaveis globais e mutex
HANDLE Mutex1;
HANDLE Mutex2;

int** matriz;
submatriz* submtz;
valores valoresmenu;

int contagem = 0;
int total = 0;
int verificada = 0;
double tempototal;

int main() {
	setlocale(LC_CTYPE, "pt_BR.UTF-8");
	menu();
	return 0;
}


void menu() {
	int x = 1, opc = 0, n, n2, c;
	bool gen = false;
	//valores valoresmenu;
	valoresmenu.matrizlinha = 0;
	valoresmenu.matrizcoluna = 0;
	valoresmenu.seed = 0;
	valoresmenu.submatrizlinha = 0;
	valoresmenu.submatrizcoluna = 0;
	valoresmenu.numthreads = 1;
	while (opc != 8) {
		printf("|----------------------------------------------------------------------------------------------------------------|\n"
			"| TAMANHO DA MATRIZ: %dx%d  || SEED: %d  || TAMANHO DAS SUBMATRIZES: %dx%d  || NÚMERO DE THREADS: %d     \n"
			"|----------------------------------------------------------------------------------------------------------------|\n"
			"|1) Definir o tamanho da matriz.                                                                                 |\n"
			"|2) Definir semente para o gerador de números aleatórios.                                                        |\n"
			"|3) Preencher a matriz com números aleatórios.                                                                   |\n"
			"|4) Definir o tamanho das submatrizes.                                                                           |\n"
			"|5) Definir o numero de Threads.                                                                                 |\n"
			"|6) Executar.                                                                                                    |\n"
			"|7) Visualizar o tempo de execução e quantidade de números primos.                                               |\n"
			"|8) Encerrar.                                                                                                    |\n"
			"|----------------------------------------------------------------------------------------------------------------|\n", valoresmenu.matrizlinha, valoresmenu.matrizcoluna, valoresmenu.seed, valoresmenu.submatrizlinha, valoresmenu.submatrizcoluna, valoresmenu.numthreads);

		cin >> opc;
		switch (opc) {
		case 1:
			if (valoresmenu.matrizcoluna != 0 || valoresmenu.matrizlinha != 0)
				limpar();
			cout << "Informe o tamanho da matriz:\nQuantidade de linhas:\n";
			cin >> valoresmenu.matrizlinha;
			cout << "Quantidade de colunas:\n";
			cin >> valoresmenu.matrizcoluna;
			gen = false;
			system("cls");
			break;
		case 2:
			cout << "Informe a seed:\n";
			cin >> valoresmenu.seed;
			gen = false;
			system("cls");
			break;
		case 3:
			if (valoresmenu.matrizlinha <= 0 || valoresmenu.matrizcoluna <= 0 || valoresmenu.seed <= 0) {
				cout << "Informe os valores primeiro.\n";
				break;
			}
			else {
				gen = matrizgen(valoresmenu);
				system("cls");
				cout << "Matriz Gerada.\n";
			}
			break;
		case 4:
			if (valoresmenu.matrizlinha <= 0 || valoresmenu.matrizcoluna <= 0) {
				cout << "Informe o tamanho da matriz primeiro.\n";
				break;
			}
			cout << "Informe o tamanho das submatrizes:\nQuantidade de linhas:\n";
			while (x == 1) {
				cin >> n;
				if (n == 0) {
					system("cls");
					break;
				}
				else if (n > valoresmenu.matrizlinha) {
					cout << "\nValor invalido (Submatriz maior que a matriz original).\nInforme um valor valido.\n";
					x = 1;
				}
				else {
					x = 0;
					valoresmenu.submatrizlinha = n;
				}
			}
			x = 1;
			while (x == 1) {
				cout << "\nQuantidade de colunas:\n";
				cin >> n2;
				if (n2 == 0) {
					//system("cls");
					break;
				}
				else if (n2 * n > valoresmenu.matrizcoluna * valoresmenu.matrizlinha) {
					cout << "\nValor invalido (Submatriz maior que a matriz original).\nInforme um valor valido.\n";
					x = 1;
				}
				else {
					x = 0;
					valoresmenu.submatrizcoluna = n2;
					system("cls");
				}
			}
			x = 1;
			break;
		case 5:
			cout << "Informe o numero de threads:\n";
			cin >> valoresmenu.numthreads;
			system("cls");
			break;
		case 6:
			if (!gen) {
				cout << "Gere a matriz primeiro.\n";
				break;
			}
			else if (valoresmenu.matrizlinha <= 0 || valoresmenu.matrizcoluna <= 0 || valoresmenu.seed <= 0) {
				cout << "Informe os valores primeiro.\n";
				break;
			}
			else if (valoresmenu.submatrizlinha <= 0 || valoresmenu.submatrizcoluna <= 0 || valoresmenu.numthreads <= 1) {
				cout << "Tamanho das submatrizes e/ou numero de threads nao informado. Deseja realizar a execucao serial?\n[1] Sim.\n[2] Nao.\n";
				cin >> c;
				if (c == 1) {
					if (valoresmenu.submatrizlinha == 0 || valoresmenu.submatrizcoluna == 0) {
						valoresmenu.submatrizlinha = valoresmenu.matrizlinha;
						valoresmenu.submatrizcoluna = valoresmenu.matrizcoluna;
					}
					exe(valoresmenu);
					break;
				}
				else {
					cout << "Informe os valores primeiro.\n";
					break;
				}
			}
			else {
				exe(valoresmenu);
			}

			break;
		case 7:
			tempo();
			break;
		case 8:
			break;
		default:
			break;
		}
	}
}

void limpar() {
	for (int i = 0; i < valoresmenu.matrizlinha; i++)
		delete[] matriz[i];
	delete[] matriz;
}

bool matrizgen(valores valoresmenu) {
	int i, j, temp;
	srand(valoresmenu.seed);
	matriz = new int* [valoresmenu.matrizlinha];
	for (i = 0; i < valoresmenu.matrizlinha; i++) {
		matriz[i] = new int[valoresmenu.matrizcoluna];
	}
	for (i = 0; i < valoresmenu.matrizlinha; i++) {
		for (j = 0; j < valoresmenu.matrizcoluna; j++) {
			temp = rand();
			matriz[i][j] = temp;
		}
	}
	return true;
}

bool primo(int valor) {
	int i;
	if (valor <= 1)
		return false;
	if (valor == 2 || valor == 3)
		return true;
	if (valor % 2 == 0)
		return false;
	for (i = 3; i <= valor / 2; i++) {
		if (valor % i == 0)
			return false;
	}
	return true;
}

int exe(valores valoresmenu) {
	int i = 0, j = 0, a = 0, m = 0;
	thrd* th;
	time_t tinicial, tfinal;

	Mutex1 = CreateMutex(NULL, FALSE, NULL);
	Mutex2 = CreateMutex(NULL, FALSE, NULL);

	th = new thrd[valoresmenu.numthreads];

	total = subm(valoresmenu);

	if (contagem != 0) {
		contagem = 0;
	}

	for (i = 0; i < total; i++)
		submtz[i].exe = false;

	HANDLE* Thread = new HANDLE[valoresmenu.numthreads];

	for (i = 0; i < valoresmenu.numthreads; i++) {
		th[i].id = i;
		th[i].cont = 0;
		th[i].parada = false;
	}
	tinicial = clock();
	for (i = 0; i < valoresmenu.numthreads; i++) {
		Thread[i] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)&atrsub, (&th[i]), CREATE_SUSPENDED, NULL);
	}
	cout << "Aguarde a execução.";

	for (int j = 0; j < valoresmenu.numthreads; j++)
		ResumeThread(Thread[j]);

	verificada = 0;
	WaitForMultipleObjects(valoresmenu.numthreads, Thread, TRUE, INFINITE);

	tfinal = clock();

	tempototal = double(tfinal - tinicial) / double(CLOCKS_PER_SEC);
	CloseHandle(Mutex1);
	CloseHandle(Mutex2);

	for (int i = 0; i < valoresmenu.numthreads; i++) {
		CloseHandle(Thread[i]);
	}
	system("cls");
	cout << "\nExecução finalizada.\n";

	return 0;
}

int subm(valores valoresmenu) {
	int qntsub, temp, tamm, tamsub, a = 0, aux, qnt2, i, j, n, z = 0;
	tamm = (valoresmenu.matrizcoluna * valoresmenu.matrizlinha);
	tamsub = (valoresmenu.submatrizcoluna * valoresmenu.submatrizlinha);
	qntsub = (tamm / tamsub);
	n = 0;
	if ((tamm % tamsub) == 0) {
		submtz = new submatriz[qntsub];
		submtz[0].iniciolinha = 0;
		submtz[0].iniciocoluna = 0;

		for (a = 0; a < qntsub; a++) {
			if (a > 0) {
				submtz[a].iniciolinha = submtz[a - 1].fimlinha;
				submtz[a].iniciocoluna = submtz[a - 1].fimcoluna + 1;

				if (submtz[a].iniciocoluna == valoresmenu.matrizcoluna) {
					submtz[a].iniciolinha = submtz[a].iniciolinha + 1;
					submtz[a].iniciocoluna = 0;
				}
			}
			z = 0;
			aux = submtz[a].iniciocoluna;
			while (z <= tamsub) {
				for (i = submtz[a].iniciolinha; i <= valoresmenu.matrizlinha; i++) {
					for (j = aux; j < valoresmenu.matrizcoluna; j++) {
						submtz[a].fimlinha = i;
						submtz[a].fimcoluna = j;
						z++;
						if (z == tamsub)
							break;
					}
					aux = 0;
					if (z == tamsub)
						break;
				}
				if (z == tamsub)
					break;
			}
			if (a > qntsub)
				break;
		}
		temp = qntsub;
	}

	else {
		qnt2 = qntsub + 1;
		submtz = new submatriz[qnt2];
		submtz[0].iniciolinha = 0;
		submtz[0].iniciocoluna = 0;


		for (a = 0; a < qntsub; a++) {
			if (a > 0) {
				submtz[a].iniciolinha = submtz[a - 1].fimlinha;
				submtz[a].iniciocoluna = submtz[a - 1].fimcoluna + 1;

				if (submtz[a].iniciocoluna == valoresmenu.matrizcoluna) {
					submtz[a].iniciolinha = submtz[a].iniciolinha + 1;
					submtz[a].iniciocoluna = 0;
				}
			}
			z = 0;
			aux = submtz[a].iniciocoluna;
			while (z <= tamsub) {
				for (i = submtz[a].iniciolinha; i <= valoresmenu.matrizlinha; i++) {
					for (j = aux; j < valoresmenu.matrizcoluna; j++) {
						submtz[a].fimlinha = i;
						submtz[a].fimcoluna = j;
						z++;
						if (z == tamsub)
							break;
					}
					aux = 0;
					if (z == tamsub)
						break;
				}
				if (z == tamsub)
					break;
			}
			if (a > qntsub)
				break;
		}
		submtz[qnt2 - 1].iniciolinha = submtz[qnt2 - 2].fimlinha;
		submtz[qnt2 - 1].iniciocoluna = submtz[qnt2 - 2].fimcoluna + 1;

		if (submtz[qnt2 - 1].iniciocoluna > valoresmenu.matrizcoluna) {
			submtz[qnt2 - 1].iniciolinha += 1;
			submtz[qnt2 - 1].iniciocoluna = 0;
		}

		submtz[qnt2 - 1].fimlinha = valoresmenu.matrizlinha - 1;
		submtz[qnt2 - 1].fimcoluna = valoresmenu.matrizcoluna - 1;
		temp = qnt2;
	}
	return temp;
}

void atrsub(thrd th) {
	int m;

	m = th.id;

	do {
		th.cont = 0;
		WaitForSingleObject(Mutex1, INFINITE);
		if (submtz[m].exe == true) {
			m++;
		}

		else {
			
			submtz[m].exe = true;
			verificada++;
		}
		ReleaseMutex(Mutex1);

		th.cont = busca(m);

		WaitForSingleObject(Mutex2, INFINITE);
		contagem += th.cont;
		ReleaseMutex(Mutex2);

	} while (verificada < total);
	_endthread();
}

int tempo() {
	cout << "Números primos encontrados: " << contagem << "\n";
	cout << "Tempo de execução: " << tempototal << " segundo(s). \n";
	return 0;
}

int busca(int m) {

	int i, j = 0, n, cont = 0;

	i = submtz[m].iniciolinha, j = submtz[m].iniciocoluna;
	while (i <= submtz[m].fimlinha) {
		n = matriz[i][j];
		if (primo(n)) {
			cont++;
		}
		j++;
		if (j == valoresmenu.matrizcoluna) {
			j = 0;
			i++;
		}
		if (i == submtz[m].fimlinha)
			if (j > submtz[m].fimcoluna)
				break;
	}
	return cont;
}