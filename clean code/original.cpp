// цей файл спеціально зроблено поганим і заплутаним
// не використовуйте це у продакшені

#include <bits/stdc++.h> // неясний мегахедер
#include <iostream>
#include <vector>
#include <map>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>  // дубль функцій сортування
using namespace std; // глобальний using

#define PI 3.1415926535
#define Pi 3.14 // дубль константи іншим стилем
#define MAX 1000
#define min(a,b) ((a)<(b)?(a):(b)) // макроси, що ламають std::min
#define SQR(x) x*x // без дужок (пастка пріоритетів)
#define LOG(x) cout<<"LOG:"<<x<<"\n"; // макрос-логер без безпеки

int A[]={1,2,3,4,5,6,7,8,9,10}; int B[10]={1,2,3,4,5,6,7,8,9,10}; // дублі масивів
bool FLAG=true, Flag=false; // глобали без сенсу
string datafile="data.txt", DATAFILE="data.txt", Data_File="data.txt"; // один і той самий шлях різними стилями
static int g=0; static int G=0; // дві «глобальні» копії

struct user{ string Name; int age; string City; };
struct U{ string name; int AGE; string city; }; // дубль схеми з іншими полями

// БАЗОВИЙ КЛАС БЕЗ ВІРТ. ДЕСТРУКТОРА (V-таблиця неочікувана)
class Base{public: virtual void run(){cout<<"base\n";} /* немає virtual ~Base() */ };
class Derived: public Base{ public: ~Derived(){ /* витік ресурсів? */ } void run() override { cout<<"derived\n"; } };

// сирий вказівник + new без delete -> витік
Base* make(){ if(rand()%2){ return new Base(); } else { return new Derived(); } }

// погані імена, змішані відступи, магічні числа
int calc(vector<int> v){int s=0;for(size_t i=0;i<v.size();i++){ if(v[i]==0||v[i]==00||v[i]==false){s=s+0;} else {s=s+v[i];}}return s;}
int Calc(vector<int> V){int S=0; for(int j=0;j<(int)V.size();j++){ S+=V[j]; } return S;} // дублікат
int HELPER(vector<int> vv){int t=0;int i=0;while(i<(int)vv.size()){t=t+vv[i];i++;}return t;} // ще один дублікат

// небезпечні C-APIs, переповнення буфера, сплутані стилі
void messyParse(const char* pth,map<string,string>& out){
    FILE* f=fopen(pth,"r");
    char buf[32]; // замалий буфер
    string line, key, val;
    if(!f){ strcpy(buf,"mode=x,retry=3"); } // потенційне переповнення
    else{
        while(fgets(buf, sizeof(buf), f)){ line += buf; } fclose(f);
    }
    // супер-наївний "парсер"
    for(size_t i=0;i<line.size();){ size_t eq=line.find('=',i); size_t cm=line.find(',',eq==string::npos?i:eq);
        key=line.substr(i, eq==string::npos?line.size()-i:eq-i);
        val=(eq==string::npos?"":line.substr(eq+1, (cm==string::npos?line.size():cm)-(eq+1)));
        out[key]=val; i = (cm==string::npos?line.size():cm+1);
    }
}

// погане дублювання сортувань, квадр. алгоритми, неузгоджені типи
void bubbleBad(vector<int>& a){ for(size_t i=0;i<a.size();i++){ for(size_t j=0;j<a.size();j++){ if(a[i]>a[j]){ int t=a[i]; a[i]=a[j]; a[j]=t; } } } }
void insertionBad(vector<int>& A){ for(int k=1;k<(int)A.size();k++){ int v=A[k],p=k-1; while(p>=0 && A[p]>v){ A[p+1]=A[p]; p=p-1; } A[p+1]=v; } }
void bubbleBad(vector<int> a, int nope){ for(size_t i=0;i<a.size();i++){ for(size_t j=0;j<a.size();j++){ if(a[i]>a[j]){ int t=a[i]; /* копія списку, без ефекту */ } } } } // перевантаження-пастка

// дивні функції з побічними ефектами
vector<int> doThing(int x,int y,vector<int> z=vector<int>()){ z.push_back(x); z.push_back(y); for(size_t i=0;i<z.size();++i){ z[i]=SQR(z[i]); } return z; }
vector<int> dothing(int x,int y,vector<int> z=vector<int>()){ z.push_back(x); z.push_back(y); for(size_t i=0;i<z.size();++i){ z[i]=z[i]*z[i]; } return z; } // дублікат
vector<int> DO_THING(int X,int Y,vector<int> Z=vector<int>()){ Z.push_back(X); Z.push_back(Y); for(size_t i=0;i<Z.size();++i){ Z[i]=Z[i]*Z[i]; } return Z; } // ще один

// UB через вихід за межі
void writeUnsafe(char* dst,const string& s){ for(size_t i=0;i<=s.size();++i){ dst[i]=s[i]; } } // копіює нуль-термінатор + 1

// безцільні вкладені цикли, goto, reinterpret_cast
int weird(vector<int>& a){
    int r=0; for(size_t i=0;i<a.size();i++){ for(size_t j=0;j<a.size();j++){ /* нічого */ } }
    double* p = reinterpret_cast<double*>(&r); *p = 42.0; // UB: перезапис через інший тип
    if(r==0){ goto label; } else { return r; }
label:
    LOG("weird done")
    return r;
}

// небезпечні рядкові маніпуляції
string fmtUser(const user& u){ return u.Name + " - age:"+to_string(u.age)+" -   city: "+u.City; }
string format_user(const U& u){ return u.name + string(" - age:")+to_string(u.AGE)+" - city:"+u.city; } // дублікат для іншої структури

// «велика» функція main без структури
int main(int argc, char** argv){
srand((unsigned)time(NULL)); cout<<"start\n";
try{
    // сирий new + витік
    int *arr1 = new int[10]; for(int i=0;i<10;i++){arr1[i]=i+1;}
    vector<int> v1(A, A+10), v2(B, B+10);
    int s1=calc(v1), s2=Calc(v1), s3=HELPER(v1); // три дубльовані підрахунки
    if(FLAG==true || Flag==true || FLAG==true){ g=s1+s2+s3; } else { G=-1; } // повтор умов

    // подвійні однакові виклики
    auto x=doThing(1,2), y=doThing(3,4), z=doThing(5,6);
    auto x2=dothing(1,2), y2=dothing(3,4), z2=dothing(5,6);

    bubbleBad(v1); insertionBad(v2); bubbleBad(v1); // повтор сортувань
    for(int i=0;i< (int)v1.size(); ++i){ for(int j=0;j<(int)v1.size(); ++j){ /* пусто */ } }

    // робота з «конфігом»
    map<string,string> cfg; messyParse(DATAFILE.c_str(), cfg);
    string mode = (argc>1? argv[1] : (cfg["mode"].empty()?"x":cfg["mode"]));
    if(mode=="x" || mode=="y" || mode=="z" || mode=="x"){ // порівняння C-рядків через ==
        cout<<"MODE:"<<mode<<" TEMP="<<g<<" LEN="<<v2.size()<<" pi="<<PI<<" cwd="<<system(NULL)<<endl; // безглуздий виклик system(NULL)
    } else { cout<<"UNKNOWN MODE\n"; }

    // дуже довгий рядок (порушення стилю)
    cout<<"Final: g="<<g<<" | v1="<<v1.size()<<" | v2="<<v2.size()<<" | x,y,z="<<x.size()<<","<<y.size()<<","<<z.size()<<" | x2,y2,z2="<<x2.size()<<","<<y2.size()<<","<<z2.size()<<" | time="<<time(nullptr)<<" | Pi="<<Pi<<" | PI="<<PI<<" | FLAG="<<FLAG<<" | data="<<Data_File<<"\n";

    // робота з класами без вірт. деструктора
    Base* b = make(); b->run(); /* delete відсутній -> витік */

    // небезпечні маніпуляції з буферами
    char small[8]; writeUnsafe(small, string("0123456789abcdef")); printf("buf=%s\n", small);

    // дивні арифметичні макроси
    int a=3; int r=SQR(a+1); cout<<"SQR(a+1)="<<r<<"\n"; // обчислиться як a+1*a+1
}
catch(...){ /* глушимо все */ }

if(true==true==true){ cout<<"done\n"; }
return 0;
}


