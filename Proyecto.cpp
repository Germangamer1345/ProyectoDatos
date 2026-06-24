#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <direct.h>
#include "Proyecto.h"

using namespace std;

/*Esta paret es solo por si ocurre un error en las rutas tomadas ver que rutas
 se tomaron a la hora de compilar las cuales me mostraran cuales fueron los errores cometidos,
 entonces puede ser completamente saltados para este proyecto */

FILE* abrirExamen(const char* modo) {
    char cwd[512];
    if (_getcwd(cwd, sizeof(cwd)) != NULL) {
        /* DEBUG: Directorio actual: <cwd>
            cout << "DEBUG: Directorio actual: " << cwd << "\n";
        */
    }

    const char* rutas[] = {"Examen.txt", "output/Examen.txt", "../Examen.txt"};//rutas disponibles
    for (int i = 0; i < 3; i++) {
        /* DEBUG: Intentando abrir: <ruta> modo=<modo>
           Rutas probadas en orden: "Examen.txt", "output/Examen.txt", "../Examen.txt"
             cout << "DEBUG: Intentando abrir: " << rutas[i] << " modo=" << modo << "\n";
        */
        FILE* arch = fopen(rutas[i], modo);
        if (arch != NULL) {
            /* DEBUG: Abierto correctamente: <ruta>
               Ejemplo: cout << "DEBUG: Abierto correctamente: " << rutas[i] << "\n";
            */
            return arch;
        }
    }
    return NULL;
}

void GenExam();
void ModificarExamen();
void AplicarExamen();

void menu(){
    int opc;
    do {
        system("cls");

        //--MENÚ PRINCIPAL--
        cout << "================================\n";
        cout << "|     GENERADOR DE EXAMENES     |\n";
        cout << " ===============================\n";
        cout << "|[1]. Generar examen...........|\n";
        cout << "|[2]. Modificar examen.........|\n";
        cout << "|[3]. Aplicar examen...........|\n";
        cout << "|[4]. Salir....................|\n";
        cout << "===============================\n";
        cout << "Opcion: ";

        cin >> opc;

        switch (opc) {
            case 1:
                GenExam();
                system("pause");
                break;
            case 2:
                ModificarExamen();
                system("pause");
                break;
            case 3:
                AplicarExamen();
                system("pause");
                break;
            case 4:
                cout << "\nGracias por usar el generador de examenes.\n";
                system("pause");
                break;
            default:
                // Si meten letras o números inválidos, limpiamos
                cin.clear();
                char desecho[100];
                cin.getline(desecho, 100);
                cout << "Opcion invalida\n";
                system("pause");
                break;
        }

    } while (opc != 4);
}

void GenExam(){
    //creamos el primer nodo
    Reactivo* inicio = new Reactivo;
    inicio->sig = NULL; 
    inicio->ant = NULL;

    Reactivo* actual = inicio; 
    char resp='s';

    FILE* arch = abrirExamen("w");
    if(arch == NULL){
        cout << "Error de apertura\n";
        delete inicio; 
        return;
    }

    //Empezamos a crear las preguntas con sus respectivas respuestas
    while(resp=='s'||resp=='S'){
        cout<<"Pregunta: ";
        cin >> ws;
        cin.getline(actual->pregunta,300);

        cout<<"Respuesta 1: ";
        cin.getline(actual->op1,100);

        cout<<"Respuesta 2: ";
        cin.getline(actual->op2,100);

        cout<<"Respuesta 3: ";
        cin.getline(actual->op3,100);

        cout<<"Respuesta 4: ";
        cin.getline(actual->op4,100);

        cout<<"Respuesta correcta (1-4): ";
        cin >> actual->correcta;

        cout<<"Puntaje: ";
        cin >> actual->puntaje;

        cout<<"Agregar otro reactivo? (s/n): ";
        cin >> resp;

        if(resp=='s' || resp=='S'){
            Reactivo* nuevo = new Reactivo();//creamos unnuevo nodo para otra pregunta
            nuevo->sig = NULL;
            nuevo->ant = actual;
            actual->sig = nuevo;
            actual = nuevo;
        }
    }

    Reactivo* aux = inicio;
    while(aux != NULL){
        //Lo guardamos todo en el rachivo
        fprintf(arch,":p;%s\n",aux->pregunta);
        fprintf(arch,":op1;%s\n",aux->op1);
        fprintf(arch,":op2;%s\n",aux->op2);
        fprintf(arch,":op3;%s\n",aux->op3);
        fprintf(arch,":op4;%s\n",aux->op4);
        fprintf(arch,":r;op%d\n",aux->correcta);
        fprintf(arch,"%d.\n",aux->puntaje);
        aux = aux->sig;
    }

    fclose(arch);
    cout<<"\nExamen guardado correctamente\n";

    Reactivo* borrar;
    while(inicio!=NULL){
        borrar = inicio;
        inicio = inicio->sig;
        delete borrar;//liberamos memoria
    }
}

void ModificarExamen(){
    FILE* arch = abrirExamen("r");
    if(arch == NULL){
        cout << "No existe el examen\n";
        return;
    }

    Reactivo* inicio = NULL;
    Reactivo* actual = NULL;
    char linea[300];

    while(fgets(linea,300,arch)){
        Reactivo* nuevo = new Reactivo();
        nuevo->sig = NULL;
        nuevo->ant = actual;

        //lee y asigna cada campo correspondiente
        sscanf(linea, ":p;%[^\n]", nuevo->pregunta);
        fgets(linea,300,arch); sscanf(linea, ":op1;%[^\n]", nuevo->op1);
        fgets(linea,300,arch); sscanf(linea, ":op2;%[^\n]", nuevo->op2);
        fgets(linea,300,arch); sscanf(linea, ":op3;%[^\n]", nuevo->op3);
        fgets(linea,300,arch); sscanf(linea, ":op4;%[^\n]", nuevo->op4);
        fgets(linea,300,arch); sscanf(linea, ":r;op%d", &nuevo->correcta);
        fgets(linea,300,arch); sscanf(linea, "%d.", &nuevo->puntaje);

        if(inicio == NULL){
            inicio = nuevo;
        }else{
            actual->sig = nuevo;
        }
        actual = nuevo;
    }
    fclose(arch);

    int i = 1;
    Reactivo* temp = inicio;
    while(temp != NULL){
        cout << i << ". " << temp->pregunta << endl;
        temp = temp->sig;
        i++;
    }
    //comenzamos a modificar
    int op;
    cout << "\nQue pregunta quieres modificar?: ";
    cin >> op;

    temp = inicio;
    int cont = 1;
    while(temp != NULL && cont < op){
        temp = temp->sig;//se posiciona en el nodo a modificar
        cont++;
    }

    if(temp == NULL){
        cout << "Opcion invalida\n";
        return;
    }

    //Asignamos la nueva pregunta y respuestas
    cin >> ws;
    cout << "Nueva pregunta: "; cin.getline(temp->pregunta,300);
    cout << "Respuesta 1: "; cin.getline(temp->op1,100);
    cout << "Respuesta 2: "; cin.getline(temp->op2,100);
    cout << "Respuesta 3: "; cin.getline(temp->op3,100);
    cout << "Respuesta 4: "; cin.getline(temp->op4,100);
    cout << "Correcta (1-4): "; cin >> temp->correcta;
    cout << "Puntaje: "; cin >> temp->puntaje;

    //Abrimos para reescribir el examen
    arch = abrirExamen("w");
    temp = inicio;
    while(temp != NULL){
        fprintf(arch,":p;%s\n",temp->pregunta);
        fprintf(arch,":op1;%s\n",temp->op1);
        fprintf(arch,":op2;%s\n",temp->op2);
        fprintf(arch,":op3;%s\n",temp->op3);
        fprintf(arch,":op4;%s\n",temp->op4);
        fprintf(arch,":r;op%d\n",temp->correcta);
        fprintf(arch,"%d.\n",temp->puntaje);
        temp = temp->sig;
    }
    fclose(arch);

    cout << "\nExamen modificado correctamente\n";

    Reactivo* borrar;
    while(inicio != NULL){
        borrar = inicio;
        inicio = inicio->sig;
        delete borrar;
    }
}

void AplicarExamen() {
        system("cls");
        /* DEBUG: Entrando a AplicarExamen()...
                 cout << "DEBUG: Entrando a AplicarExamen()...\n";
        */

    FILE* arch = abrirExamen("r");
    if (arch == NULL) {
        cout << "Error: No se pudo abrir el archivo Examen.txt\n";
        return;
    }

    Reactivo* inicio = NULL;
    Reactivo* actual = NULL;
    char linea[300];

    while (fgets(linea, 300, arch)) {
        Reactivo* nuevo = new Reactivo();
        nuevo->sig = NULL;
        nuevo->ant = actual;

        //cargamos las preguntas para aplicarlas
        sscanf(linea, ":p;%[^\n]", nuevo->pregunta);
        fgets(linea, 300, arch); sscanf(linea, ":op1;%[^\n]", nuevo->op1);
        fgets(linea, 300, arch); sscanf(linea, ":op2;%[^\n]", nuevo->op2);
        fgets(linea, 300, arch); sscanf(linea, ":op3;%[^\n]", nuevo->op3);
        fgets(linea, 300, arch); sscanf(linea, ":op4;%[^\n]", nuevo->op4);
        fgets(linea, 300, arch); sscanf(linea, ":r;op%d", &nuevo->correcta);
        fgets(linea, 300, arch); sscanf(linea, "%d.", &nuevo->puntaje);

        if (inicio == NULL) {
            inicio = nuevo;
        } else {
            actual->sig = nuevo;
        }
        actual = nuevo;
    }
    fclose(arch);

    if (inicio == NULL) {
        cout << "Error: La lista enlazada quedo vacia tras leer el archivo.\n";
        return;
    }

    int puntajeTotalExamen = 0;
    int puntajeObtenido = 0;
    int respuestaAlumno;
    int numPregunta = 1;
    Reactivo* temp = inicio;

    cout << "========================================\n";
    cout << "|          INICIANDO EXAMEN            |\n";
    cout << "========================================\n\n";

    while (temp != NULL) {
        puntajeTotalExamen += temp->puntaje;

        cout << "Pregunta " << numPregunta << ": " << temp->pregunta << " (" << temp->puntaje << " pts)\n";
        cout << "1) " << temp->op1 << "\n";
        cout << "2) " << temp->op2 << "\n";
        cout << "3) " << temp->op3 << "\n";
        cout << "4) " << temp->op4 << "\n";
        
        do {
            cout << "Tu respuesta (1-4): ";
            cin >> respuestaAlumno;
            if (respuestaAlumno < 1 || respuestaAlumno > 4) {
                cout << "Opcion invalida. Intenta de nuevo.\n";
            }
        } while (respuestaAlumno < 1 || respuestaAlumno > 4);

        if (respuestaAlumno == temp->correcta) {
            puntajeObtenido += temp->puntaje;
        }

        cout << "-----\n";
        temp = temp->sig;
        numPregunta++;
    }

    cout << "\n========================================\n";
    cout << "|          EXAMEN FINALIZADO           |\n";
    cout << "========================================\n";
    cout << "Puntaje obtenido: " << puntajeObtenido << " de " << puntajeTotalExamen << " puntos posibles.\n";
    
    if (puntajeTotalExamen > 0) {
        double calificacion = ((double)puntajeObtenido / puntajeTotalExamen) * 100;
        cout << "Calificacion final: " << calificacion << " / 100\n";
    }
    cout << "========================================\n\n";

    Reactivo* borrar;
    while (inicio != NULL) {
        borrar = inicio;
        inicio = inicio->sig;
        delete borrar;
    }
}