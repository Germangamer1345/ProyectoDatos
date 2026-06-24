#ifndef PROYECTODATOS_H
#define PROYECTODATOS_H

struct Reactivo{
    char pregunta[300];

    char op1[100];
    char op2[100];
    char op3[100];
    char op4[100];
    
    int correcta;
    int puntaje;

    Reactivo*sig;
    Reactivo*ant;
};
void menu();
void GenExam();
void ModificarExamen();
void AplicarExamen();
#endif