/* MÓDULO DE EMPRÉSTIMOS(F4 e F5)
Ordem de uso:
   - Início do programa: carregarEmprestimos e carregarPendencias
   - Durante: registrarEmprestimo, devolverEmprestimo, calcularAtraso, gerarPendencia
   - Fim do programa: salvarEmprestimos, salvarPendencias, liberarEmprestimos, liberarPendencias*/

#ifndef emprestimos_h
#define emprestimos_h

typedef struct {
    int dia; 
    int mes;
    int ano;
} Data;

typedef struct {
    int id_emprestimo; //ID que representa o registro do emprestimo
    int id_brinquedo; //ID que representa o brinquedo
    int id_ofertante; //ID que representa o dono do brinquedo
    int id_interessado; //ID que representa os pais que pegaram o brinquedo emprestado 
    Data data_inicio; //Inicio do empréstimo
    Data data_prevista; //Fim previsto do empréstimo
    Data data_real; // Data que o brinquedo foi entregue | 00/00/0000 para caso de ainda não entregue
    int estado; //1 para "Em andamento" e 0 para "Encerrado"
} Emprestimo;

typedef struct {
    int id_pendencia; //identifica cada cobrança
    int id_emprestimo; //liga a cobrança ao emprestimo
    int dias_de_atraso; //atraso no momento que a cobrança foi gerada
    double valor; //valor em reais
    Data data_geracao; //dia que a pendencia foi criada
} Pendencia;

Emprestimo *inicializarEmprestimos(int *capacidade,int *quantidade); //cria o vetor vazio; devolve NULL se faltar memória
int registrarEmprestimo(Emprestimo **emprestimo,int *quantidade,int *capacidade,int id_brinquedo,int id_ofertante,int id_interessado,Data data_inicio,Data data_prevista); //0=registrado, -1=falha de memória
int ehBissexto(int ano); //verificar se o ano é bissexto
int diasNoMes(int mes,int ano); //dias do mês (considera ano bissexto)
int dataParaDias(Data d); //converte a data em total de dias, para comparar datas
int diferencaDias(Data inicio,Data final); //devolve final menos inicial, em dias. Negativo se a final for anterior à inicial
Emprestimo *buscarEmprestimo(Emprestimo *emprestimo,int quantidade_emprestimo,int id_emprestimo); //devolve o endereço do empréstimo com esse ID, ou NULL se não existir
int devolverEmprestimo(Emprestimo *emprestimo,int quantidade,int id_emprestimo,Data devolucao); //Retorna -1 se não existe emprestimo no id, -2 para emprestimo já devolvido e 0 para devolução registrada com sucesso
int calcularAtraso(const Emprestimo *emprestimo,Data data_atual); //Encerrado: usa data_real; em andamento: usa data_atual, devolve zero quando não houve atraso e o data_atual é ignorado caso o empréstimo já esteja encerrado
Pendencia *inicializarPendencias(int *capacidade,int *quantidade); //cria o vetor vazio; devolve NULL se faltar memória
int gerarPendencia(Pendencia **pendencia,int *quantidade,int *capacidade,const Emprestimo *emprestimo,Data data_atual,double valor_por_dia); //0=pendência gerada,-1=Falha na memória, -2=sem atraso
int salvarEmprestimos(const Emprestimo *emprestimos,int quantidade); //0=salvo, -1=não abriu o arquivo
Emprestimo *carregarEmprestimos(int *capacidade,int *quantidade); //arquivo inexistente devolve vetor vazio; NULL se faltar memória
int salvarPendencias(const Pendencia *pendencias,int quantidade); //0=salvo, -1=não abriu o arquivo
Pendencia *carregarPendencias(int *capacidade,int *quantidade); //arquivo inexistente devolve vetor vazio; NULL se faltar memória
void liberarEmprestimos(Emprestimo **emprestimo,int *quantidade, int *capacidade); //libera o vetor e zera quantidade e capacidade
void liberarPendencias(Pendencia **pendencias,int *quantidade, int *capacidade); //libera o vetor e zera quantidade e capacidade

#endif