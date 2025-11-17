#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <list>
#include <algorithm>
#include <iomanip>
#include <utility>

using namespace std;

// Classe Mercadoria (Produto)
class Mercadoria {
private:
    string designacao;
    string ramo;
    double precoUnitario;
    int quantidadeEmEstoque;

public:
    Mercadoria(string d, string r, double p, int q)
        : designacao(std::move(d)), ramo(std::move(r)), precoUnitario(p), quantidadeEmEstoque(q) {}

    const string& obterDesignacao() const { return designacao; }
    const string& obterRamo() const { return ramo; }
    double apurarValorTotal() const { return precoUnitario * quantidadeEmEstoque; }
    double obterPrecoUnitario() const { return precoUnitario; }
    int obterQuantidade() const { return quantidadeEmEstoque; }
    void reduzirEstoque(int quant) { quantidadeEmEstoque -= quant; }
    void aumentarEstoque(int quant) { quantidadeEmEstoque += quant; }
};

// Classe GestorDeAcervo (Sistema de Inventário)
class GestorDeAcervo {
private:
    // vector<Produto>: lista de produtos
    vector<Mercadoria> acervoDeMercadorias; 
    // set<string>: categorias únicas de produtos
    set<string> ramosSingulares; 
    // map<string, int>: contagem de produtos por categoria
    map<string, int> registroDeContagemPorRamo;
    // map<string, double>: valor total em estoque por categoria
    map<string, double> capitalPorRamo;
    // list<string>: histórico de produtos vendidos
    list<string> registroHistoricoDeTransacoes;

    void atualizarRegistros(const Mercadoria& item, int alteracaoEstoque) {
        if (alteracaoEstoque != 0) {
            string r = item.obterRamo();

            registroDeContagemPorRamo[r] += alteracaoEstoque;
            capitalPorRamo[r] += item.obterPrecoUnitario() * alteracaoEstoque;
            
            ramosSingulares.insert(r);

            // Se a contagem chegar a zero ou menos, remove a categoria dos mapas/set
            if (registroDeContagemPorRamo[r] <= 0) {
                registroDeContagemPorRamo.erase(r);
                capitalPorRamo.erase(r);
                ramosSingulares.erase(r);
            }
        }
    }

public:
    void CadastrarMercadoria(const string& nome, const string& ramo, double preco, int quantidade);
    void LocalizarPeca(const string& nome) const;
    void ExibirPorRamo(const string& ramoAlvo) const;
    double ApurarBalançoGeral() const;
    void EfetuarTransacao(const string& nome, int quantidade);
    void ExibirHistorico() const;
    void MostrarRelatorio() const;
};

// Implementações dos Métodos

// Adicionar produtos
void GestorDeAcervo::CadastrarMercadoria(const string& nome, const string& ramo, double preco, int quantidade) {
    if (quantidade <= 0 || preco <= 0 || ramo.empty()) {
        cout << "Tentativa de cadastro com valores inadequados. Operação cancelada.\n";
        return;
    }

    auto it = std::find_if(acervoDeMercadorias.begin(), acervoDeMercadorias.end(),
                           [&nome](const Mercadoria& m) { return m.obterDesignacao() == nome; });

    if (it != acervoDeMercadorias.end()) {
        it->aumentarEstoque(quantidade);
        atualizarRegistros(*it, quantidade);
        cout << "Estoque de '" << nome << "' incrementado em " << quantidade << " unidades.\n";
    } else {
        Mercadoria nova(nome, ramo, preco, quantidade);
        acervoDeMercadorias.push_back(nova);
        ramosSingulares.insert(ramo);
        registroDeContagemPorRamo[ramo] += quantidade;
        capitalPorRamo[ramo] += preco * quantidade;
        cout << "Nova mercadoria '" << nome << "' cadastrada com sucesso.\n";
    }
}

// Buscar produto por nome
void GestorDeAcervo::LocalizarPeca(const string& nome) const {
    auto it = std::find_if(acervoDeMercadorias.begin(), acervoDeMercadorias.end(),
                           [&nome](const Mercadoria& m) { return m.obterDesignacao() == nome; });

    if (it != acervoDeMercadorias.end()) {
        cout << "\n--- Peça Encontrada ---\n";
        cout << "Designação: " << it->obterDesignacao() << "\n";
        cout << "Ramo: " << it->obterRamo() << "\n";
        cout << "Preço Unitário: R$ " << fixed << setprecision(2) << it->obterPrecoUnitario() << "\n";
        cout << "Quantia em Reserva: " << it->obterQuantidade() << "\n";
        cout << "Valor Estimado em Reserva: R$ " << fixed << setprecision(2) << it->apurarValorTotal() << "\n";
    } else {
        cout << "\nPeça com designação '" << nome << "' não consta no acervo.\n";
    }
}

// Listar produtos de uma categoria
void GestorDeAcervo::ExibirPorRamo(const string& ramoAlvo) const {
    cout << "\n--- Acervo do Ramo: " << ramoAlvo << " ---\n";
    bool achou = false;
    for (const auto& item : acervoDeMercadorias) {
        if (item.obterRamo() == ramoAlvo) {
            cout << "  " << item.obterDesignacao() << " | Preço: R$ " << fixed << setprecision(2) << item.obterPrecoUnitario()
                      << " | Estoque: " << item.obterQuantidade() << "\n";
            achou = true;
        }
    }
    if (!achou) {
        cout << "  Nenhuma mercadoria encontrada neste ramo.\n";
    }
}

// Calcular valor total do inventário
double GestorDeAcervo::ApurarBalançoGeral() const {
    double valorTotal = 0.0;
    // Iterar sobre o map<string, double> capitalPorRamo
    for (const auto& par : capitalPorRamo) {
        valorTotal += par.second;
    }
    return valorTotal;
}

// Registrar venda
void GestorDeAcervo::EfetuarTransacao(const string& nome, int quantidade) {
    if (quantidade <= 0) {
        cout << "Transação inválida: Quantidade deve ser positiva.\n";
        return;
    }

    auto it = std::find_if(acervoDeMercadorias.begin(), acervoDeMercadorias.end(),
                           [&nome](const Mercadoria& m) { return m.obterDesignacao() == nome; });

    if (it != acervoDeMercadorias.end()) {
        if (it->obterQuantidade() >= quantidade) {
            it->reduzirEstoque(quantidade);
            // Adiciona ao histórico (list<string>)
            for (int i = 0; i < quantidade; ++i) {
                registroHistoricoDeTransacoes.push_back(nome);
            }
            
            // Atualiza os mapas com a redução (passa quantidade negativa)
            atualizarRegistros(*it, -quantidade);

            cout << "Venda de " << quantidade << " unidades de '" << nome << "' registrada. Novo estoque: " << it->obterQuantidade() << ".\n";
        } else {
            cout << "Transação não realizada: Estoque insuficiente de '" << nome << "'. Disponível: " << it->obterQuantidade() << ".\n";
        }
    } else {
        cout << "Transação não realizada: Mercadoria '" << nome << "' não encontrada.\n";
    }
}

// Exibir o histórico de vendas (list<string>)
void GestorDeAcervo::ExibirHistorico() const {
    cout << "\n--- Registro Histórico de Transações (Recente Primeiro) ---\n";
    if (registroHistoricoDeTransacoes.empty()) {
        cout << "Nenhuma transação registrada até o momento.\n";
        return;
    }
    int cont = 1;
    // Usa reverse_iterator para mostrar do mais recente para o mais antigo (opcionalmente)
    for (auto it = registroHistoricoDeTransacoes.rbegin(); it != registroHistoricoDeTransacoes.rend(); ++it) {
        cout << "  " << cont++ << ". Transacionada: " << *it << "\n";
        if (cont > 15) break;
    }
    cout << "Total de Transações no Histórico: " << registroHistoricoDeTransacoes.size() << "\n";
}

// Exibir relatório de contagem e capital por ramo
void GestorDeAcervo::MostrarRelatorio() const {
    cout << "\n======================================================\n";
    cout << "              RESUMO DE GESTÃO DE ACERVO              \n";
    cout << "======================================================\n";
    cout << ":: Balanço Geral do Capital: R$ " << fixed << setprecision(2) << ApurarBalançoGeral() << "\n";
    cout << ":: Quantidade Total de Mercadorias Distintas: " << acervoDeMercadorias.size() << "\n";
    cout << ":: Ramos Ativos (set<string>): " << ramosSingulares.size() << "\n";

    for (const auto& ramo : ramosSingulares) {
        cout << "   -> " << ramo << "\n";
    }

    cout << "\n:: Detalhamento por Ramo (map<string, int> e map<string, double>)\n";
    for (const auto& par : registroDeContagemPorRamo) {
        cout << "   [" << par.first << "]: "
                  << " Total de Itens: " << par.second
                  << " | Capital: R$ " << fixed << setprecision(2) << capitalPorRamo.at(par.first) << "\n";
    }

    cout << "\n======================================================\n";
}

int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");
    GestorDeAcervo meuAcervo;

    cout << "--- Inicialização do Sistema de Inventário (Gestor de Acervo) ---\n";

    // Adicionando produtos e testando a atualização de estoque e registros
    meuAcervo.CadastrarMercadoria("Teclado Mecânico X", "Periféricos", 450.00, 10);
    meuAcervo.CadastrarMercadoria("Mouse Ultraleve", "Periféricos", 120.50, 25);
    meuAcervo.CadastrarMercadoria("Monitor 27 Pol 4K", "Telas", 2800.00, 5);
    meuAcervo.CadastrarMercadoria("Cabo HDMI Reforçado", "Cabos e Adaptadores", 45.00, 50);
    meuAcervo.CadastrarMercadoria("Monitor 27 Pol 4K", "Telas", 2800.00, 2);

    meuAcervo.MostrarRelatorio();

    cout << "\n--- Operação de Busca ---\n";
    meuAcervo.LocalizarPeca("Mouse Ultraleve");

    cout << "\n--- Operações de Transação (Venda) ---\n";
    meuAcervo.EfetuarTransacao("Teclado Mecânico X", 3);
    meuAcervo.EfetuarTransacao("Mouse Ultraleve", 15);
    meuAcervo.EfetuarTransacao("Monitor 27 Pol 4K", 7); // Venda que zera o estoque de Telas
    meuAcervo.EfetuarTransacao("Cabo HDMI Reforçado", 55); // Estoque insuficiente

    meuAcervo.MostrarRelatorio(); // Verifica se a categoria "Telas" foi removida

    meuAcervo.ExibirPorRamo("Periféricos");
    meuAcervo.ExibirPorRamo("Telas");
    
    meuAcervo.ExibirHistorico();

    return 0;
}