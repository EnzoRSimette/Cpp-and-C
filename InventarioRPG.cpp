#include <iostream>

using namespace std;

struct Item {
    string nome;
    int dano;
    float peso;
};

class Inventario {
    public:
        Item* inventario;
        int qtdItens = 0;
        int capacidade;
        Inventario(int tamanho) {
            inventario = new Item[tamanho]();
            capacidade = tamanho;
        }

        void AdicionarItem(string nome, int dano, float peso) {
            if (qtdItens >= capacidade)
                {
                    cout << "Inventário cheio!\n";
                    return;
                }
            inventario[qtdItens] = Item{nome, dano, peso};
            qtdItens++;
            cout << "Item \"" << nome << "\" adicionado!" << endl;
        }

        int ListarItens() {
            if (qtdItens == 0) {
                cout << "NAO HA ITENS NO INVENTARIO" << endl;
                return 0;
            }
            for (int i=0; i < qtdItens; i++) {
                string NomeDoItem = inventario[i].nome;
                int DanoDoItem = inventario[i].dano;
                float PesoDoItem = inventario[i].peso;
                cout << "Item " << i+1 << ": Nome - " << NomeDoItem << ", Dano - " << DanoDoItem << ", Peso - " << PesoDoItem << endl;
            }
            return 0;
        }

        void RemoverItem(string nomeRemovido) {
            for (int i=0; i < qtdItens; i++) {
                if (inventario[i].nome == nomeRemovido) {
                    inventario[i] = inventario[i + 1];
                    inventario[qtdItens] = Item{};
                    qtdItens--;
                    break;
                }
            }
            cout << "Seu item: \"" << nomeRemovido << "\" foi removido com sucesso!" << endl;
        }

        void AbrirInventario() {
            bool rodando = true;
            while (rodando) {
                cout << "1 - Adicionar item \n 2 - Listar itens \n 3 - Remover item \n 4 - Sair" << endl;
                int x;
                cin >> x;
                switch (x) {
                    case 1:
                        {
                        string Nome;
                        int Dano;
                        float Peso;
                        cout << "Qual vai ser o nome do item? ";
                        cin >> Nome;
                        cout << endl;
                        cout << "Qual vai ser o dano do item? ";
                        cin >> Dano;
                        cout << endl;
                        cout << "Qual vai ser o peso do item? ";
                        cin >> Peso;
                        cout << endl;
                        AdicionarItem(Nome, Dano, Peso);
                        break;
                        }
                    case 2:
                        ListarItens();
                        break;
                    case 3:
                        {
                        string Nome;
                        cout << "Digite o nome do item ";
                        cin >> Nome;
                        RemoverItem(Nome);
                        break;
                        }
                    case 4:
                        rodando = false;
                        break;
                    default:
                        cout << "Não é uma opção válida" << endl;
                        continue;
                }
            }
            cout << "Muito obrigado por jogar: Gerencie seu Inventario!";
            LiberarMemoria();
        }

        void LiberarMemoria() {
            delete[] inventario;
        }
};

int main() {
    auto MeuInventario = new Inventario(5);
    MeuInventario->AbrirInventario();
    delete MeuInventario;
}