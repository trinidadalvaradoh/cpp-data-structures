#include <iostream>
#include <string>
using namespace std;

class Balon{
    private:
        string tipoDeporte;
        float volumen;
        float peso;
    public:
        Balon();
        void setTipo(string);
        void setVolumen(float);
        void setPeso(float);
        string getTipo();
        float getVolumen();
        float getPeso();
        void ver();
};

Balon::Balon(){
    tipoDeporte="NN";
    volumen=0.0;
    peso=0.0;
}
void Balon::setTipo(string t)
    { tipoDeporte = t; }
void Balon::setVolumen(float n)
    { volumen = n; }
void Balon::setPeso(float n)
    { peso = n; }
string Balon::getTipo()
    { return tipoDeporte; }
float Balon::getVolumen()
    { return volumen; }
float Balon::getPeso()
    { return peso; }
void Balon::ver(){
    cout<<"balon: "<<endl;
    cout<<"tipoDeporte: "<<tipoDeporte<<endl;
    cout<<"volumen: "<<volumen<<endl;
    cout<<"peso: "<<peso<<endl;
}

struct nodo
{   Balon info;
    nodo *sig;
};

class Pila
{   private:
        nodo *Top;
    public:
        Pila();
        ~Pila();
        void push(Balon n);
        void pop();
        void mostrar_pila();
        float mayorpeso();
        float sumaVolumen();
};

Pila::Pila(){
    Top=NULL;
}

Pila::~Pila(){
    while(Top){
        pop();
    }
}

void Pila::push(Balon n)
{   nodo *q;
    q=new nodo;
    q->info.setTipo(n.getTipo());
    q->info.setPeso(n.getPeso());
    q->info.setVolumen(n.getVolumen());

    q->sig=Top;
    Top=q;
}

void Pila::pop()
{   nodo *q;
    if(Top){
        q=Top;
        Top=Top->sig;
        delete q;
    }
}

void Pila::mostrar_pila(){
    nodo *q;
    q=Top;
    while(q){
        q->info.ver();
        q=q->sig;
    }
}
float Pila::mayorpeso(){
    Pila aux;
    float mayor=-1;
    while(Top)
    { if(Top->info.getPeso()>mayor){
        mayor = Top->info.getPeso();
        }
    aux.push(Top->info);
    pop();
    }
    while(aux.Top)
    { push(aux.Top->info);
        aux.pop();
    }
return mayor;
}
float Pila::sumaVolumen(){
    Pila aux;
    float suma=0;
    while(Top){
        suma = suma + Top->info.getVolumen();
        aux.push(Top->info);
        pop();
    }
    while(aux.Top){
        push(aux.Top->info);
        aux.pop();
    }
    return suma;
}    
//funciones externas
void llenarArreglo(Pila Arreglo[], int n){
    string tipo;
    float volumen, peso;
    int cantiBalones;

    for(int i=0; i<n; i++){
        cout<<"Pila numero: "<<i<<endl;
        cout<<"ingrese cuantos balones tendra esta pila: "<<endl;
        cin>>cantiBalones;
        
        for(int j=0; j<cantiBalones; j++){
        Balon b;
        cout<<"ingrese tipo de deporte: "<<endl;
        cin>>tipo;
        b.setTipo(tipo);
        cout<<"ingrese el volumen: "<<endl;
        cin>>volumen;
        b.setVolumen(volumen);
        cout<<"ingrese el peso del Balon: "<<endl;
        cin>>peso;
        b.setPeso(peso);

        Arreglo[i].push(b);
        }
    }
}

void mostrarArreglo(Pila Arreglo[], int n){
    for(int i=0; i<n; i++){
    cout<<"Los numeros de la Pila: "<<i<<endl;
    Arreglo[i].mostrar_pila();
    }
}

float sumaVolumenArreglo(Pila Arreglo[], int n){
    float s=0;
    for(int i=0;i<n;i++){
        s = Arreglo[i].sumaVolumen() + s;
    }
return s;
}

float mayorPesoArreglo(Pila Arreglo[], int n){
    float mayor=-1;
    for(int i=0;i<n;i++){
        float mayordeestapila = Arreglo[i].mayorpeso();
        if(mayordeestapila>mayor){
            mayor=mayordeestapila;
        }
    }
return mayor;
}

int main()
{
    Pila Arreglo[50];
    int n;
    int opcion;

    cout<<"ingrese n°Pilas que tiene el Arreglo: "<<endl;
    cin>>n;

    do{
        cout<<endl;
        cout<<"1.llenar arreglo"<<endl;
        cout<<"2. Mostar Arreglo"<<endl;
        cout<<"3.Suma Volumen"<<endl;
        cout<<"4. Mayor Peso"<<endl;
        cout<<"5. salir del programa "<<endl;
        cout<<"ingrese opcion:"<<endl;
        cin>>opcion;

        if(opcion==1){
            llenarArreglo(Arreglo,n);
        }
        else if(opcion==2){
            mostrarArreglo(Arreglo,n);
        }
        else if(opcion==3){
            cout<<"Suma total de volumenes: "<<sumaVolumenArreglo(Arreglo,n)<<endl;
        }
        else if(opcion==4){
            cout<<"Mayor peso entre los balones: "<<mayorPesoArreglo(Arreglo,n)<<endl;
        }
        else if(opcion==5){
            cout<<"fin del programa "<<endl;
        }
        else{
            cout<<"opcion invalida "<<endl;
        }
    } while(opcion!=5);
    return 0;
}

