// Dada uma fila de inteiros, escreva um programa que exclua todos os números negativos
// sem alterar a posição dos outros elementos da fila

#include <iostream>
#include <cstdlib>

using namespace std;

struct No {
    float info;
    No* prox;
};

struct Fila {
    No* ini;
    No* fim;
};

// inicia lista
Fila* cria() {
    Fila* f = new Fila;
    f->ini = nullptr;
    f->fim = nullptr;
    return f;
}

// verifica se vazia
bool vazia(Fila* f) {
    return (f->ini == nullptr);
}

// insere elementos
void insere(Fila* f, float v) {
    No* p = new No;
    if (!p) {
        cerr << "Erro de alocação\n";
        exit(1);
    }
    p->info = v;
    p->prox = nullptr;

    if (f->fim != nullptr)
        f->fim->prox = p;

    f->fim = p;

    if (f->ini == nullptr)
        f->ini = p;
}

// remove
float retira(Fila* f) {
    if (vazia(f)) {
        cerr << "Fila vazia.\n";
        exit(1);
    }
    No* p = f->ini;
    float v = p->info;

    f->ini = f->ini->prox;
    delete p;

    if (f->ini == nullptr)
        f->fim = nullptr;

    return v;
}

// criacao da fila auxiliar - para excluir tudo e manter a mesma ordem
void removeNegativos (Fila* f){
    Fila* auxiliar = cria();

    // enquanto fila nao vazia, retira elemento a elemento
    while(!vazia(f)){
        float valor = retira(f);

        // se for 0 ou + salava na fila auxiliar
        if(valor >= 0){
            insere(auxiliar, valor);
        }
    }

    // passa os elementos negativos para a fila auxiliar
    while(!vazia(auxiliar)){
        float valor = retira(auxiliar);
        insere(f, valor);
    }

    // libera fila auxiliar
    delete auxiliar;
}

// imprime
void imprime(Fila* f) {
    for (No* q = f->ini; q != nullptr; q = q->prox)
        cout << q->info << " | ";
}

// libera
void libera(Fila* f) {
    No* q = f->ini;
    while (q != nullptr) {
        No* t = q->prox;
        delete q;
        q = t;
    }
    delete f;
}

int main() {
    Fila* f = cria();

    insere(f, -4.0);
    insere(f, 3.5);
    insere(f, 2.5);
    insere(f, -3.5);
    insere(f, 1.5);
    insere(f, -1.5);
    insere(f, -2.0);


    cout << "Fila original: ";
    imprime(f);

    cout << endl;

    removeNegativos(f);

    cout << "Fila apos remocao: ";
    imprime(f);


    libera(f);
    return 0;
}
