#include <stdio.h>
#include <stdlib.h>
#include "emprestimos.h"

Emprestimo *inicializarEmprestimos(int *capacidade,int *quantidade) {
    Emprestimo *emprestimo;
    *capacidade=3;
    *quantidade=0;
    emprestimo=malloc(sizeof(Emprestimo)*(*capacidade));
    if(emprestimo==NULL) {
        return NULL;
    }
    return emprestimo;
}

int registrarEmprestimo(Emprestimo **emprestimo,int *quantidade,int *capacidade,int id_brinquedo,int id_ofertante,int id_interessado,Data data_inicio,Data data_prevista) {
    int novoTam = *capacidade;
    Emprestimo *temp;
    if(*quantidade>=*capacidade) {
        novoTam+=2;
        temp=realloc(*emprestimo,sizeof(Emprestimo)*novoTam);
        if(temp==NULL) {
            return -1;
        } else {
            *emprestimo=temp;
            *capacidade=novoTam;
        }
    }

    (*emprestimo)[*quantidade].id_emprestimo = 1+*quantidade;

    
    (*emprestimo)[*quantidade].id_brinquedo=id_brinquedo;

    (*emprestimo)[*quantidade].id_ofertante=id_ofertante;

    (*emprestimo)[*quantidade].id_interessado=id_interessado;

    (*emprestimo)[*quantidade].data_inicio=data_inicio;

    (*emprestimo)[*quantidade].data_prevista=data_prevista;

    ((*emprestimo)[*quantidade]).data_real.dia= 0;
    ((*emprestimo)[*quantidade]).data_real.mes= 0;
    ((*emprestimo)[*quantidade]).data_real.ano= 0;
    ((*emprestimo)[*quantidade]).estado= 1;

    (*quantidade)++;
    return 0;
}

int ehBissexto(int ano) {
    if(((ano%4==0)&&(ano%100!=0)) || (ano%400==0)) {
        return 1;
    } else {
        return 0;
    }
}
int diasNoMes(int mes,int ano) {
    static const int dias_por_mes[12]={31,28,31,30,31,30,31,31,30,31,30,31};

    if(mes==2 && ehBissexto(ano)==1) {
        return 29;
    }
    return dias_por_mes[mes-1];
}
int dataParaDias(Data d) {
    int total=0;
    for(int i=1;i<d.ano;i++) {
        if(ehBissexto(i)==1) {
            total+=366;
        } else {
            total+=365;
        }
    }
    for(int i=1;i<d.mes;i++) {
        total+=diasNoMes(i,d.ano);
    }
    total+=d.dia;

    return total;
}
int diferencaDias(Data inicio,Data final) {
    int dias_inicial=dataParaDias(inicio);
    int dias_final=dataParaDias(final);

    return dias_final-dias_inicial;
}
Emprestimo *buscarEmprestimo(Emprestimo *emprestimo,int quantidade_emprestimo,int id_emprestimo) {
    for(int i=0;i<quantidade_emprestimo;i++) {
        if(emprestimo[i].id_emprestimo==id_emprestimo) {
            return &emprestimo[i];
        }
    }
    return NULL;
}
int devolverEmprestimo(Emprestimo *emprestimo,int quantidade,int id_emprestimo,Data devolucao) {
    Emprestimo *encontrado=buscarEmprestimo(emprestimo,quantidade,id_emprestimo);
    if(encontrado==NULL) {
        return -1; 
    }
    if(encontrado->estado==0) {
        return -2; 
    }
    encontrado->data_real=devolucao;
    encontrado->estado=0;
    return 0; 
}
int calcularAtraso(const Emprestimo *emprestimo,Data data_atual) {
    Data final;
    if(emprestimo->estado==0) {
        final=emprestimo->data_real;
    } else {
        final=data_atual;
    }
    int atraso=diferencaDias(emprestimo->data_prevista,final);
    if(atraso>0) {
        return atraso;
    } else {
        return 0;
    }
}

Pendencia *inicializarPendencias(int *capacidade,int *quantidade) {
    Pendencia *pendencia;
    *capacidade=3;
    *quantidade=0;
    pendencia=malloc(sizeof(Pendencia)*(*capacidade));
    if(pendencia==NULL) {
        return NULL;
    }
    return pendencia;
}

int gerarPendencia(Pendencia **pendencia,int *quantidade,int *capacidade,const Emprestimo *emprestimo,Data data_atual,double valor_por_dia) {
    int atraso=calcularAtraso(emprestimo,data_atual);
    if(atraso<=0) {
        return -2;
    }
    int novoTam = *capacidade;
    Pendencia *temp;
    if(*quantidade>=*capacidade) {
        novoTam+=2;
        temp=realloc(*pendencia,sizeof(Pendencia)*novoTam);
        if(temp==NULL) {
            return -1;
        } else {
            *pendencia=temp;
            *capacidade=novoTam;
        }
    }

    (*pendencia)[*quantidade].id_pendencia = 1+*quantidade;

    (*pendencia)[*quantidade].id_emprestimo = emprestimo->id_emprestimo;

    (*pendencia)[*quantidade].dias_de_atraso = atraso;

    (*pendencia)[*quantidade].valor = atraso*valor_por_dia;

    (*pendencia)[*quantidade].data_geracao = data_atual;

    (*quantidade)++;
    return 0;
}

int salvarEmprestimos(const Emprestimo *emprestimos,int quantidade) {
    FILE *arquivo = fopen("emprestimos.txt","w");
    if(arquivo==NULL) {
        return -1;
    }
    for(int i=0;i<quantidade;i++) {
        fprintf(arquivo, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
        emprestimos[i].id_emprestimo,
        emprestimos[i].id_brinquedo,
        emprestimos[i].id_ofertante,
        emprestimos[i].id_interessado,
        emprestimos[i].data_inicio.dia,
        emprestimos[i].data_inicio.mes,
        emprestimos[i].data_inicio.ano,
        emprestimos[i].data_prevista.dia,
        emprestimos[i].data_prevista.mes,
        emprestimos[i].data_prevista.ano,
        emprestimos[i].data_real.dia,
        emprestimos[i].data_real.mes,
        emprestimos[i].data_real.ano,
        emprestimos[i].estado);
    }
    fclose(arquivo);
    return 0;
}
Emprestimo *carregarEmprestimos(int *capacidade,int *quantidade) {
    Emprestimo *vetor=inicializarEmprestimos(capacidade,quantidade);
    if(vetor==NULL) {
        return NULL;
    }
    FILE *arquivo=fopen("emprestimos.txt","r");
    if(arquivo==NULL) {
        return vetor;
    }
    Emprestimo novo;
    while(fscanf(arquivo,"%d %d %d %d %d %d %d %d %d %d %d %d %d %d",&novo.id_emprestimo,&novo.id_brinquedo,&novo.id_ofertante,&novo.id_interessado,&novo.data_inicio.dia,&novo.data_inicio.mes,&novo.data_inicio.ano,&novo.data_prevista.dia,&novo.data_prevista.mes,&novo.data_prevista.ano,&novo.data_real.dia,&novo.data_real.mes,&novo.data_real.ano,&novo.estado)==14) {
        int novoTam = *capacidade;
        Emprestimo *temp;
        if(*quantidade>=*capacidade) {
            novoTam+=2;
            temp=realloc(vetor,sizeof(Emprestimo)*novoTam);
            if(temp==NULL) {
                free(vetor);
                fclose(arquivo);
                return NULL;
            } else {
                vetor=temp;
                *capacidade=novoTam;
            }
        }
        vetor[*quantidade]=novo;
        (*quantidade)++;  
    }
    fclose(arquivo);
    return vetor;
}
int salvarPendencias(const Pendencia *pendencias,int quantidade) {
    FILE *arquivo = fopen("pendencias.txt","w");
    if(arquivo==NULL) {
        return -1;
    }
    for(int i=0;i<quantidade;i++) {
        fprintf(arquivo, "%d %d %d %.2f %d %d %d\n",
        pendencias[i].id_pendencia,
        pendencias[i].id_emprestimo,
        pendencias[i].dias_de_atraso,
        pendencias[i].valor,
        pendencias[i].data_geracao.dia,
        pendencias[i].data_geracao.mes,
        pendencias[i].data_geracao.ano);
    }
    fclose(arquivo);
    return 0;
}
Pendencia *carregarPendencias(int *capacidade,int *quantidade) {
    Pendencia *vetor=inicializarPendencias(capacidade,quantidade);
    if(vetor==NULL) {
        return NULL;
    }
    FILE *arquivo=fopen("pendencias.txt","r");
    if(arquivo==NULL) {
        return vetor;
    }
    Pendencia novo;
    while(fscanf(arquivo,"%d %d %d %lf %d %d %d",&novo.id_pendencia,&novo.id_emprestimo,&novo.dias_de_atraso,&novo.valor,&novo.data_geracao.dia,&novo.data_geracao.mes,&novo.data_geracao.ano)==7) {
        int novoTam = *capacidade;
        Pendencia *temp;
        if(*quantidade>=*capacidade) {
            novoTam+=2;
            temp=realloc(vetor,sizeof(Pendencia)*novoTam);
            if(temp==NULL) {
                free(vetor);
                fclose(arquivo);
                return NULL;
            } else {
                vetor=temp;
                *capacidade=novoTam;
            }
        }
        vetor[*quantidade]=novo;
        (*quantidade)++;  
    }
    fclose(arquivo);
    return vetor;
}
void liberarEmprestimos(Emprestimo **emprestimo,int *quantidade, int *capacidade) {
    free(*emprestimo);
    *emprestimo=NULL;
    *quantidade=0;
    *capacidade=0;
}
void liberarPendencias(Pendencia **pendencias,int *quantidade, int *capacidade) {
    free(*pendencias);
    *pendencias=NULL;
    *quantidade=0;
    *capacidade=0;
}


