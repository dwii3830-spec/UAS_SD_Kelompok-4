#include <iostream>
#include <vector>
#include <cctype>
#include <string>
#include <iomanip>
using namespace std;

string formatJam(int jam, int menit) {
    string menitStr = (menit < 10 ? "0" : "") + to_string(menit);

    if (jam == 0)  return "12:" + menitStr + " AM";
    if (jam < 12)  return to_string(jam) + ":" + menitStr + " AM";
    if (jam == 12) return "12:" + menitStr + " PM";

    return to_string(jam - 12) + ":" + menitStr + " PM";
}
struct Penerbangan {
    string kode, maskapai, asal, tujuan;
    int tgl, bln, thn, jam, menit;

    string getJam() const { return formatJam(jam, menit); }
    string getTgl() const { return to_string(tgl)+"/"+to_string(bln)+"/"+to_string(thn); }
};
struct Maskapai { string nama; bool tersedia; };

// LINKED LIST - Riwayat
struct NHistory { string aksi; NHistory* next; NHistory(string a):aksi(a),next(nullptr){} };
class LinkedListHistory {
    NHistory* head = nullptr;

public:
    void tambah(string a) { NHistory* n=new NHistory(a); n->next=head; head=n; }
    void tampil() {
        if (!head) { cout<<"  Belum ada riwayat.\n"; return; }
        NHistory* c=head; int no=1;
        while(c){ cout<<"  "<<no++<<". "<<c->aksi<<"\n"; c=c->next; }
    }
    ~LinkedListHistory(){ while(head){ auto t=head; head=head->next; delete t; } }
};
//STACK – Undo
struct NStack { Penerbangan data, lama; string op; NStack* next; };
class Stack {
    NStack* top = nullptr;

public:
    bool isEmpty() { return !top; }
    void push(string op, Penerbangan p, Penerbangan l={}) {
        NStack* n=new NStack(); n->op=op; n->data=p; n->lama=l; n->next=top; top=n;
    }
    NStack* pop() { if(!top)return nullptr; auto t=top; top=top->next; return t; }

    ~Stack(){ while(top){ auto t=top; top=top->next; delete t; } }
};

//  3. QUEUE - Antrian
struct NQueue { Penerbangan data; NQueue* next; NQueue(Penerbangan p):data(p),next(nullptr){} };
class Queue {
    NQueue *depan=nullptr, *belakang=nullptr;

public:
    void enqueue(Penerbangan p) {
        NQueue* n=new NQueue(p);
        if(!belakang) depan=belakang=n;
        else { belakang->next=n; belakang=n; }
    }
    void dequeue() {
        if(!depan)return; auto t=depan; depan=depan->next;
        if(!depan)belakang=nullptr; delete t;
    }
    void reset() { while(depan)dequeue(); }
    void tampil() {
        if(!depan){cout<<"  Antrian keberangkatan kosong.\n";return;}

        cout<<"  WAKTU KEBERANGKATAN PALING AWAL HINGGA TERAKHIR\n";
        cout<<"  "<<left<<setw(4)<<"No"<<setw(10)<<"Kode"<<setw(12)<<"Maskapai"
            <<setw(16)<<"Rute"<<setw(14)<<"Tanggal"<<"Jam\n";

        cout<<"  "<<string(66,'-')<<"\n";
        NQueue* c=depan; int no=1;

        while(c){
            cout<<"  "<<left<<setw(4)<<no++<<setw(10)<<c->data.kode
                <<setw(12)<<c->data.maskapai
                <<setw(16)<<c->data.asal+"-"+c->data.tujuan
                <<setw(14)<<c->data.getTgl()<<c->data.getJam()<<"\n";
            c=c->next;
        }
    }
    ~Queue(){ reset(); }
};

//  4. BST - Hierarki ─
struct NBST { Penerbangan data; NBST *kiri=nullptr, *kanan=nullptr; NBST(Penerbangan p):data(p){} };
class BST {
    NBST* root=nullptr;
    NBST* ins(NBST* n,Penerbangan p){
        if(!n)return new NBST(p);
        if(p.kode<n->data.kode)n->kiri=ins(n->kiri,p);
        else if(p.kode>n->data.kode)n->kanan=ins(n->kanan,p);
        return n;
    }
    NBST* minN(NBST* n){ while(n->kiri)n=n->kiri; return n; }
    NBST* del(NBST* n,string k){
        if(!n)return nullptr;
        if(k<n->data.kode)n->kiri=del(n->kiri,k);
        else if(k>n->data.kode)n->kanan=del(n->kanan,k);
        else {
            if(!n->kiri){auto t=n->kanan;delete n;return t;}
            if(!n->kanan){auto t=n->kiri;delete n;return t;}
            auto s=minN(n->kanan); n->data=s->data; n->kanan=del(n->kanan,s->data.kode);
        }
        return n;
    }
    void inorder(NBST* n,int& no){
        if(!n)return; inorder(n->kiri,no);
        cout<<"  "<<left<<setw(4)<<no++<<setw(10)<<n->data.kode<<setw(12)<<n->data.maskapai
            <<setw(16)<<n->data.asal+"-"+n->data.tujuan<<setw(14)<<n->data.getTgl()<<n->data.getJam()<<"\n";
        inorder(n->kanan,no);
    }
    void clear(NBST* n){ if(!n)return; clear(n->kiri); clear(n->kanan); delete n; }
public:
    void insert(Penerbangan p){ root=ins(root,p); }
    void hapus(string k){ root=del(root,k); }
    void tampilInorder(){
        if(!root){cout<<"  BST kosong.\n";return;}

        cout<<"\n  MENAMPILKAN PENERBANGAN TERURUT BERDASARKAN KODE A-Z \n";

        cout<<"  "<<left<<setw(4)<<"No"<<setw(10)<<"Kode"<<setw(12)<<"Maskapai"
            <<setw(16)<<"Rute"<<setw(14)<<"Tanggal"<<"Jam\n";
        cout<<"  "<<string(66,'-')<<"\n"; int no=1; inorder(root,no);
    }
    ~BST(){ clear(root); }
};
//  N-ARY TREE - Hierarki Maskapai → Rute → Penerbangan
struct NaryLeaf {
    string kode, tgl, jam;
    NaryLeaf* next;
    NaryLeaf(string k, string t, string j)
        : kode(k), tgl(t), jam(j), next(nullptr){}
};

struct NaryRute {
    string rute;
    NaryLeaf* flights;
    NaryRute* next;
    NaryRute(string r) : rute(r), flights(nullptr), next(nullptr){}
};

struct NaryMaskapai {
    string nama;
    NaryRute* rutes;
    NaryMaskapai* next;
    int totalFlight;
    NaryMaskapai(string n) : nama(n), rutes(nullptr), next(nullptr), totalFlight(0){}
};

class NaryTree {
    NaryMaskapai* root;

    NaryMaskapai* cariMaskapai(string nama){
        NaryMaskapai* cur=root;
        while(cur){ if(cur->nama==nama)return cur; cur=cur->next; }
        NaryMaskapai* baru=new NaryMaskapai(nama);

        if(!root){ root=baru; return baru; }
        cur=root; while(cur->next)cur=cur->next; cur->next=baru;
        return baru;
    }

    NaryRute* cariRute(NaryMaskapai* m, string rute){
        NaryRute* cur=m->rutes;
        while(cur){ if(cur->rute==rute)return cur; cur=cur->next; }
        NaryRute* baru=new NaryRute(rute);

        if(!m->rutes){ m->rutes=baru; return baru; }
        cur=m->rutes; while(cur->next)cur=cur->next; cur->next=baru;
        return baru;
    }

    void hapusLeaf(string kode){
        NaryMaskapai* m=root;
        while(m){
            NaryRute* r=m->rutes;
            while(r){
                NaryLeaf* prev=nullptr, *cur=r->flights;
                while(cur){
                    if(cur->kode==kode){
                        if(prev) prev->next=cur->next;
                        else r->flights=cur->next;
                        delete cur; m->totalFlight--;
                        goto next_maskapai;
                    }
                    prev=cur; cur=cur->next;
                }
                r=r->next;
            }
            next_maskapai:
            m=m->next;
        }
    }
    void clearAll(NaryMaskapai* m){
        if(!m)return;
        clearAll(m->next);
        NaryRute* r=m->rutes;

        while(r){
            NaryRute* rn=r->next;
            NaryLeaf* l=r->flights;
            while(l){ NaryLeaf* ln=l->next; delete l; l=ln; }
            delete r; r=rn;
        }
        delete m;
    }
public:
    NaryTree() : root(nullptr) {}

    void insert(Penerbangan& p){
        NaryMaskapai* m = cariMaskapai(p.maskapai);
        string rute = p.asal + " -> " + p.tujuan;
        NaryRute* r = cariRute(m, rute);
        NaryLeaf* baru = new NaryLeaf(p.kode, p.getTgl(), p.getJam());

        if(!r->flights){ r->flights=baru; }
        else { NaryLeaf* cur=r->flights; while(cur->next)cur=cur->next; cur->next=baru; }
        m->totalFlight++;
    }

    void hapus(string kode){ hapusLeaf(kode); }

    void tampil(){
        if(!root){
            cout<<"  N-ary Tree kosong. Tambahkan penerbangan terlebih dahulu.\n";
            return;
        }
        cout<<"\n";
        cout<<"  [ROOT: SISTEM PENERBANGAN]\n";
        cout<<"  │\n";

        NaryMaskapai* m=root;
        while(m){
            bool isLastM=(m->next==nullptr);

            int cntR=0, cntF=0;
            NaryRute* tr=m->rutes;
            while(tr){cntR++; NaryLeaf* tl=tr->flights; while(tl){cntF++;tl=tl->next;} tr=tr->next;}

            cout<<"  "<<(isLastM?"└ ":"├ ");
            cout<<"┌─┐\n";

            string pre1 = isLastM ? "      " : "  │   ";
            cout<<pre1<<"│  MASKAPAI: "<<left<<setw(10)<<m->nama
                <<"                    │\n";
            cout<<pre1<<"│  Rute: "<<cntR<<"  |  Penerbangan: "
                <<setw(3)<<left<<cntF<<"             │\n";
            cout<<pre1<<"└─┘\n";
            cout<<pre1<<"\n";

            NaryRute* r=m->rutes;
            while(r){
                bool isLastR=(r->next==nullptr);
                string connector2 = isLastR ? "└ " : "├ ";
                string pre2       = isLastR ? pre1+"    " : pre1+"│   ";

                int cntFR=0; NaryLeaf* tl=r->flights; while(tl){cntFR++;tl=tl->next;}

                cout<<pre1<<connector2;
                cout<<"[ Rute: "<<left<<setw(20)<<r->rute<<"]";
                cout<<"  ("<<cntFR<<" penerbangan)\n";

                if(r->flights){
                    cout<<pre2<<"  │\n";
                    cout<<pre2<<"  │  "
                        <<left<<setw(10)<<"Kode"
                        <<setw(14)<<"Tanggal"
                        <<"Jam\n";
                    cout<<pre2<<"  │  "<<string(34,'-')<<"\n";

                    NaryLeaf* l=r->flights;
                    while(l){
                        bool isLastL=(l->next==nullptr);
                        cout<<pre2<<"  "<<(isLastL?"└─ ":"├─ ");
                        cout<<"✈ ["<<left<<setw(8)<<l->kode<<"] "
                            <<setw(14)<<l->tgl<<l->jam<<"\n";
                        l=l->next;
                    }
                } else {
                    cout<<pre2<<"  (tidak ada penerbangan)\n";
                }
                cout<<pre2<<"\n";
                r=r->next;
            }
            m=m->next;
        }
    }
    ~NaryTree(){ clearAll(root); }
};
//  5. GRAPH – Relasi Rute 
struct Edge { string tujuan, maskapai, kode; };
struct NGraf { string kota; vector<Edge> tetangga; };

class Graph {
    vector<NGraf> nodes;
    int find(string k){ for(int i=0;i<(int)nodes.size();i++) if(nodes[i].kota==k)return i; return -1; }
public:
    void tambah(string a,string t,string m,string k){
        if(find(a)==-1)nodes.push_back({a,{}});
        if(find(t)==-1)nodes.push_back({t,{}});
        nodes[find(a)].tetangga.push_back({t,m,k});
    }
    void hapus(string k){
        for(auto& n:nodes) for(int i=0;i<(int)n.tetangga.size();i++)
            if(n.tetangga[i].kode==k){n.tetangga.erase(n.tetangga.begin()+i);break;}
    }
    void tampil(){
    if(nodes.empty()){cout<<"  Graph kosong.\n"; return;}

    for(auto& n : nodes){

        if(n.tetangga.empty()) continue;
        cout<<"  ["<<n.kota<<"]";

        for(auto& e : n.tetangga)
            cout<<"\n    --> ["<<e.tujuan<<"]  via "<<e.maskapai<<"  (Kode: "<<e.kode<<")";
        cout<<"\n";
    }
}
    void cariJalur(string a,string t){
        cout<<"\n  Mencari jalur dari ["<<a<<"] ke ["<<t<<"]...\n";

        if(find(a)==-1){cout<<"  Kota asal tidak ada di graph.\n";return;}

        vector<vector<string>> q; q.push_back({a}); vector<string> vis; bool ketemu=false;
        while(!q.empty()){
            auto path=q.front(); q.erase(q.begin()); string cur=path.back();

            if(cur==t){
                cout<<"  Jalur: "; for(int i=0;i<(int)path.size();i++){if(i)cout<<" --> "; cout<<path[i];}
                cout<<"\n"; ketemu=true; break;
            }
            bool sdh=false; for(auto& d:vis)if(d==cur){sdh=true;break;} if(sdh)continue; vis.push_back(cur);
            int idx=find(cur); if(idx!=-1) for(auto& e:nodes[idx].tetangga){auto np=path; np.push_back(e.tujuan); q.push_back(np);}
        }
        if(!ketemu)cout<<"  Tidak ada jalur dari "<<a<<" ke "<<t<<".\n";
    }
};
//  Sorting
void merge(vector<Penerbangan>& a,int l,int m,int r){
    vector<Penerbangan> L(a.begin()+l,a.begin()+m+1),R(a.begin()+m+1,a.begin()+r+1);
    int i=0,j=0,k=l;

    while(i<(int)L.size()&&j<(int)R.size()){
        bool lb;
        if(L[i].thn!=R[j].thn)lb=L[i].thn<R[j].thn;
        else if(L[i].bln!=R[j].bln)lb=L[i].bln<R[j].bln;
        else if(L[i].tgl!=R[j].tgl)lb=L[i].tgl<R[j].tgl;
        else if(L[i].jam!=R[j].jam)lb=L[i].jam<R[j].jam;
        else lb=L[i].menit<=R[j].menit;
        if(lb)a[k++]=L[i++]; else a[k++]=R[j++];
    }
    while(i<(int)L.size())a[k++]=L[i++]; while(j<(int)R.size())a[k++]=R[j++];
}
void mergeSort(vector<Penerbangan>& a,int l,int r){ if(l>=r)return; int m=(l+r)/2; mergeSort(a,l,m); mergeSort(a,m+1,r); merge(a,l,m,r); }

void bubbleSort(vector<Penerbangan>& a){ int n=a.size(); for(int i=0;i<n-1;i++) for(int j=0;j<n-i-1;j++) if(a[j].kode>a[j+1].kode)swap(a[j],a[j+1]); }

void selectionSort(vector<Penerbangan>& a){ int n=a.size(); for(int i=0;i<n-1;i++){int mn=i; for(int j=i+1;j<n;j++)if(a[j].maskapai<a[mn].maskapai)mn=j; swap(a[i],a[mn]);} }

//  Searching ─
void linearSearch(vector<Penerbangan>& data,string kata){
    cout<<"\n  [Linear Search] Rute \""<<kata<<"\":\n"; bool ok=false;

    for(auto& d:data) if(d.asal==kata||d.tujuan==kata){
        cout<<"  --> "<<d.kode<<" | "<<d.maskapai<<" | "<<d.asal<<"-"<<d.tujuan<<" | "<<d.getTgl()<<" | "<<d.getJam()<<"\n"; ok=true;
    }
    if(!ok)cout<<"  Tidak ditemukan.\n";
}
int binarySearch(vector<Penerbangan>& a,string k){
    int lo=0,hi=(int)a.size()-1;
    while(lo<=hi){int m=(lo+hi)/2; if(a[m].kode==k)return m; else if(a[m].kode<k)lo=m+1; else hi=m-1;} return -1;
}

class Sistem {
    vector<Penerbangan> data;
    vector<Maskapai> maskapai={{"Garuda",false},{"Lion",false},{"Citilink",false},{"AirAsia",false}};
    int tglNow=14,blnNow=4,thnNow=2026;
    BST bst; Stack undoStack; Queue antrian; Graph graph;
    LinkedListHistory histori;
    NaryTree naryTree;

    void inputJam(int& jamOut, int& menitOut){
        while(true){
            cout<<"  Masukkan jam penerbangan (contoh: 12:00 PM atau 6:30 AM): ";
            string input; cin>>input;
            int posTitik = -1;

            for(int i=0;i<(int)input.size();i++) if(input[i]==':'){posTitik=i;break;}

            if(posTitik==-1){cout<<"  Format tidak valid! Gunakan format HH:MM\n";continue;}

            string jamStr  = input.substr(0, posTitik);
            string menitStr= input.substr(posTitik+1);

            bool validJ=true, validM=true;

            for(char c:jamStr)  if(!isdigit((unsigned char)c))validJ=false;
            for(char c:menitStr)if(!isdigit((unsigned char)c))validM=false;

            if(!validJ||!validM||jamStr.empty()||menitStr.empty()){
                cout<<"  Format tidak valid! Jam dan menit harus angka.\n"; continue;
            }
            int j=stoi(jamStr), mn=stoi(menitStr);
            if(mn<0||mn>59){cout<<"  Menit harus 0-59!\n";continue;}
            string periode; cin>>periode;

            for(char& c:periode) c=toupper((unsigned char)c);
            if(periode!="AM"&&periode!="PM"){
                cout<<"  Periode harus AM atau PM!\n"; continue;
            }
            if(periode=="AM"){
                if(j<0||j>12){cout<<"  Jam AM harus 12 atau 1-11!\n";continue;}
                jamOut=(j==12)?0:j; menitOut=mn; break;
            } else {
                if(j<1||j>12){cout<<"  Jam PM harus 1-12!\n";continue;}
                jamOut=(j==12)?12:j+12; menitOut=mn; break;
            }
        }
    }
    bool validTgl(int t,int b,int th){
        if(t<1||t>31||b<1||b>12){cout<<"  Tanggal tidak valid!\n";return false;}

        if(th<1000){cout<<"  Tahun tidak valid!\n";return false;}

        if(th<thnNow||(th==thnNow&&(b<blnNow||(b==blnNow&&t<tglNow)))){cout<<"  Tanggal sudah lewat!\n";return false;}

        if(th>thnNow+1||(th==thnNow+1&&b>blnNow)){cout<<"  Terlalu jauh!\n";return false;}
        return true;
    }
    bool hanyaHuruf(string s){ for(char c:s)if(isdigit((unsigned char)c))return false; return true; }
    bool validKode(string s){
        if(s.size() < 3){ cout<<"  Kode minimal 3 karakter!\n"; return false; }
        bool adaHuruf=false, adaAngka=false;

        for(char c:s){
            if(isalpha((unsigned char)c)) adaHuruf=true;
            else if(isdigit((unsigned char)c)) adaAngka=true;
            else { cout<<"  Kode hanya boleh huruf dan angka (tanpa spasi/simbol)!\n"; return false; }
        }
        if(!adaHuruf){ cout<<"  Kode harus mengandung huruf minimal 1 (contoh: GA001, JT202)!\n"; return false; }
        if(!adaAngka){ cout<<"  Kode harus mengandung angka minimal 3 (contoh: GA001, JT202)!\n"; return false; }
        return true;
    }
    void rebuildQueue(){
        antrian.reset();
        vector<Penerbangan> t=data;
        mergeSort(t,0,(int)t.size()-1);
        for(auto& p:t)antrian.enqueue(p);
    }
    void rebuildNary(){
        naryTree.~NaryTree();
        new (&naryTree) NaryTree();
        for(auto& p:data) naryTree.insert(p);
    }
    void header(string j){ cout<<"\n  ╔══════════════════════════════════════════════════╗\n  ║  "<<left<<setw(48)<<j<<"║\n  ╚══════════════════════════════════════════════════╝\n"; }
    void infoP(Penerbangan& d){ cout<<"  "<<d.kode<<" | "<<d.maskapai<<" | "<<d.asal<<"->"<<d.tujuan<<" | "<<d.getTgl()<<" | "<<d.getJam()<<"\n"; }
    void pilihMaskapai(int& p){
        cout<<"\n  Pilih Maskapai:\n";

        for(int i=0;i<(int)maskapai.size();i++) cout<<"  "<<i+1<<". "<<maskapai[i].nama<<" ["<<(maskapai[i].tersedia?"TERSEDIA":"TIDAK TERSEDIA")<<"]\n";
        cout<<"  Pilih: "; cin>>p;
    }
    void inputAsalTujuan(string& a,string& t){
        while(true){ cout<<"  Asal   : ";cin>>a; cout<<"  Tujuan : ";cin>>t;
            if(a==t) cout<<"  Tidak boleh sama!\n";
            else if(!hanyaHuruf(a)||!hanyaHuruf(t)) cout<<"  Tidak boleh mengandung angka!\n";
            else break;
        }
    }
    void inputTanggal(int& t, int& b, int& th){
        while(true){
            //  Input Tanggal 
            while(true){
                cout<<"  Tanggal (1-31)       : ";
                if(!(cin >> t)){ cin.clear(); cin.ignore(1000,'\n'); cout<<"  Input tidak valid!\n"; continue; }
                if(t < 1 || t > 31){ cout<<"  Tanggal harus antara 1-31!\n"; continue; }
                break;
            }
            //  Input Bulan 
            while(true){
                cout<<"  Bulan   (1-12)       : ";
                if(!(cin >> b)){ cin.clear(); cin.ignore(1000,'\n'); cout<<"  Input tidak valid!\n"; continue; }
                if(b < 1 || b > 12){ cout<<"  Bulan harus antara 1-12!\n"; continue; }
                break;
            }

            //  Input Tahun 
            while(true){
                cout<<"  Tahun   (contoh: 2026): ";
                if(!(cin >> th)){ cin.clear(); cin.ignore(1000,'\n'); cout<<"  Input tidak valid!\n"; continue; }
                if(th < 1000){ cout<<"  Tahun tidak valid!\n"; continue; }
                break;
            }
            //  Validasi gabungan (tanggal lewat / terlalu jauh) 
            if(validTgl(t, b, th)) break;
            cout<<"  Silakan ulangi input tanggal.\n\n";
        }
    }
public:
    void setMaskapai(){
        header("SET STATUS MASKAPAI");

        for(int i=0;i<(int)maskapai.size();i++) cout<<"  "<<i+1<<". "<<maskapai[i].nama<<" ["<<(maskapai[i].tersedia?"TERSEDIA":"TIDAK TERSEDIA")<<"]\n";
        int p; cout<<"\n  Pilih: ";cin>>p;

        if(p<1||p>(int)maskapai.size()){cout<<"  Tidak valid!\n";return;}
        int s; cout<<"  1. Tersedia\n  2. Tidak Tersedia\n  Pilih: ";cin>>s;

        if(s==1)maskapai[p-1].tersedia=true; else if(s==2)maskapai[p-1].tersedia=false; else{cout<<"  Tidak valid!\n";return;}
        string sts=maskapai[p-1].tersedia?"Tersedia":"Tidak Tersedia";
        cout<<"  "<<maskapai[p-1].nama<<" sekarang: "<<sts<<"\n";
        histori.tambah("Set status "+maskapai[p-1].nama+" -> "+sts);
    }
    void tambah(){
        header("TAMBAH PENERBANGAN"); Penerbangan p;
        cout<<"  Format kode: Minimal 1 huruf + 3 angka (contoh: G001, JT202, QZ303)\n";

        while(true){
            cout<<"  Kode: ";cin>>p.kode;
            for(char& c:p.kode) c=toupper((unsigned char)c);
            if(!validKode(p.kode)) continue;

            bool duplikat=false;
            for(auto& d:data)if(d.kode==p.kode){cout<<"  Kode sudah ada!\n";duplikat=true;break;}
            if(!duplikat) break;
        }
        int pilih; pilihMaskapai(pilih);

        if(pilih<1||pilih>(int)maskapai.size()){cout<<"  Tidak valid!\n";return;}

        if(!maskapai[pilih-1].tersedia){cout<<"  Maskapai tidak tersedia!\n";return;}

        p.maskapai=maskapai[pilih-1].nama;
        inputAsalTujuan(p.asal,p.tujuan); inputTanggal(p.tgl,p.bln,p.thn);
        inputJam(p.jam, p.menit);

        data.push_back(p);
        bst.insert(p);
        naryTree.insert(p);
        graph.tambah(p.asal,p.tujuan,p.maskapai,p.kode);

        undoStack.push("tambah",p); rebuildQueue();
        histori.tambah("Tambah: "+p.kode+" ("+p.asal+"->"+p.tujuan+")");

        cout<<"\n  Berhasil ditambahkan! "; infoP(p);
    }
    void cari(){
        header("CARI PENERBANGAN");
        cout<<"  1. Cari Kode (Binary Search)\n  2. Cari Kota (Linear Search)\n  Pilih: ";
        int pilih; cin>>pilih;

        if(pilih==1){
            string k; cout<<"  Kode: ";cin>>k;

            vector<Penerbangan> tmp=data; bubbleSort(tmp);
            int idx=binarySearch(tmp,k);

            if(idx!=-1){cout<<"\n  [Binary Search] Ditemukan:\n  "; infoP(tmp[idx]); histori.tambah("Cari Binary: "+k+" -> ditemukan");}
            else{cout<<"  Tidak ditemukan.\n"; histori.tambah("Cari Binary: "+k+" -> tidak ditemukan");}

        } else if(pilih==2){
            string kata; cout<<"  Nama kota: ";cin>>kata;
            linearSearch(data,kata); histori.tambah("Cari Linear kota: "+kata);
        } else cout<<"  Tidak valid!\n";
    }

    void update(){
        header("UPDATE PENERBANGAN"); string k; cout<<"  Kode: ";cin>>k;
        
        for(auto& d:data){ if(d.kode!=k)continue;

            Penerbangan lama=d; cout<<"\n  Data saat ini: "; infoP(d); cout<<"  Data baru:\n";

            int pilih; pilihMaskapai(pilih);

            if(pilih<1||pilih>(int)maskapai.size()){cout<<"  Tidak valid!\n";return;}
            if(!maskapai[pilih-1].tersedia){cout<<"  Maskapai tidak tersedia!\n";return;}
            d.maskapai=maskapai[pilih-1].nama;
            inputAsalTujuan(d.asal,d.tujuan); inputTanggal(d.tgl,d.bln,d.thn);
            inputJam(d.jam, d.menit);

            if(d.maskapai==lama.maskapai&&d.asal==lama.asal&&d.tujuan==lama.tujuan&&
                d.tgl==lama.tgl&&d.bln==lama.bln&&d.thn==lama.thn&&d.jam==lama.jam&&d.menit==lama.menit){cout<<"  Tidak ada perubahan.\n";return;}
    
            bst.hapus(lama.kode); bst.insert(d);

            graph.hapus(lama.kode); graph.tambah(d.asal,d.tujuan,d.maskapai,d.kode);
            rebuildNary();

            undoStack.push("update",d,lama); rebuildQueue();

            histori.tambah("Update: "+k);

            cout<<"\n  Berhasil diupdate! "; infoP(d); return;
        }
        cout<<"  Tidak ditemukan!\n";
    }

    void hapus(){
        header("HAPUS DATA PENERBANGAN");
        cout<<"  [INFO] Fitur ini menghapus data penerbangan secara PERMANEN.\n";
        cout<<"  Jika ingin membatalkan penghapusan, gunakan fitur [10] Batalkan Perubahan Terakhir.\n\n";
        string k; cout<<"  Kode: ";cin>>k;
        for(int i=0;i<(int)data.size();i++){ if(data[i].kode!=k)continue;
            Penerbangan p=data[i]; cout<<"\n  Data: "; infoP(p);
            cout<<"  Konfirmasi hapus permanen? (y/n): "; char c; cin>>c;
            if(c!='y'&&c!='Y'){cout<<"  Dibatalkan.\n";return;}
            data.erase(data.begin()+i);
            bst.hapus(k);
            naryTree.hapus(k);
            graph.hapus(k);
            undoStack.push("hapus",p); rebuildQueue();
            histori.tambah("Hapus: "+k);
            cout<<"  Penerbangan "<<k<<" berhasil dihapus dari sistem.\n"; return;
        }
        cout<<"  Tidak ditemukan!\n";
    }

    void tampil(){
        header("TAMPILKAN PENERBANGAN");

        if(data.empty()){cout<<"  Tidak ada data.\n";return;}
        cout<<"  1. Tanggal & Jam (Merge Sort)\n  2. Kode A-Z (Bubble Sort)\n  3. Maskapai A-Z (Selection Sort)\n  Pilih: ";

        int p; cin>>p; vector<Penerbangan> tmp=data; string met;
        if(p==1){mergeSort(tmp,0,(int)tmp.size()-1);met="Merge Sort (Tanggal)";}

        else if(p==2){bubbleSort(tmp);met="Bubble Sort (Kode)";}
        else if(p==3){selectionSort(tmp);met="Selection Sort (Maskapai)";}

        else{cout<<"  Tidak valid.\n";return;}

        cout<<"\n  ["<<met<<"]\n  "<<left<<setw(4)<<"No"<<setw(10)<<"Kode"<<setw(12)<<"Maskapai"<<setw(16)<<"Rute"<<setw(14)<<"Tanggal"<<"Jam\n";
        cout<<"  "<<string(68,'-')<<"\n";
        int no=1; for(auto& d:tmp) cout<<"  "<<left<<setw(4)<<no++<<setw(10)<<d.kode<<setw(12)<<d.maskapai<<setw(16)<<d.asal+"-"+d.tujuan<<setw(14)<<d.getTgl()<<d.getJam()<<"\n";
    }

    void undo(){
        header("BATALKAN PERUBAHAN TERAKHIR (UNDO)");

        cout<<"  [INFO] Fitur ini membatalkan operasi CRUD terakhir (tambah/update/hapus).\n";

        if(undoStack.isEmpty()){cout<<"  Tidak ada operasi yang bisa dibatalkan.\n";return;}
        NStack* top=undoStack.pop();
        cout<<"  Membatalkan operasi: ["<<top->op<<"] kode "<<top->data.kode<<"\n";

        if(top->op=="tambah"){
            for(int i=0;i<(int)data.size();i++) if(data[i].kode==top->data.kode){data.erase(data.begin()+i);break;}
            bst.hapus(top->data.kode);
            naryTree.hapus(top->data.kode);
            graph.hapus(top->data.kode);
            cout<<"  Undo tambah: penerbangan "<<top->data.kode<<" dihapus kembali.\n";
        } else if(top->op=="hapus"){
            data.push_back(top->data);
            bst.insert(top->data);
            naryTree.insert(top->data);
            graph.tambah(top->data.asal,top->data.tujuan,top->data.maskapai,top->data.kode);
            cout<<"  Undo hapus: penerbangan "<<top->data.kode<<" dikembalikan ke sistem.\n";
        } else {
            for(auto& d:data) if(d.kode==top->data.kode){
                bst.hapus(d.kode); graph.hapus(d.kode); d=top->lama;
                bst.insert(d); graph.tambah(d.asal,d.tujuan,d.maskapai,d.kode); break;
            }
            rebuildNary();
            cout<<"  Undo update: penerbangan "<<top->data.kode<<" dikembalikan ke data sebelumnya.\n";
        }
        rebuildQueue(); histori.tambah("UNDO: "+top->op+" "+top->data.kode); delete top;
    }

    void tampilAntrian(){
        header("JADWAL KEBERANGKATAN (QUEUE)");
        antrian.tampil();
    }

    void tampilBST(){
        header("DIREKTORI PENERBANGAN (BST + N-ARY TREE)");
        cout<<"  1. Daftar Kode Penerbangan A-Z (BST Inorder)\n";
        cout<<"  2. Hierarki Maskapai -> Rute -> Penerbangan (N-ary Tree)\n";
        cout<<"  Pilih: ";
        int p; cin>>p;
        if(p==1){
            bst.tampilInorder();
        } else if(p==2){
            naryTree.tampil();
            histori.tambah("Tampil N-ary Tree Hierarki");
        } else {
            cout<<"  Tidak valid!\n";
        }
    }

    void tampilGraph(){
        header("PETA RUTE PENERBANGAN (GRAPH)");
        cout<<"  1. Tampil semua koneksi antar kota\n  2. Cari jalur antar kota\n  Pilih: ";
        int p; cin>>p;
        if(p==1)graph.tampil();
        else if(p==2){ string a,t; cout<<"  Kota asal  : ";cin>>a; cout<<"  Kota tujuan: ";cin>>t; graph.cariJalur(a,t); }
        else cout<<"  Tidak valid!\n";
    }

    void tampilHistori(){
        header("LOG AKTIVITAS SISTEM (LINKED LIST)");
        histori.tampil();
    }
};

int main(){
    Sistem s; int p;
    cout<<"\n  ╔═══════════════════════════════════════════════════════╗\n";
    cout<<"  ║   SISTEM MANAJEMEN PENERBANGAN                        ║\n";
    cout<<"  ╚═══════════════════════════════════════════════════════╝\n";
    do {
        cout<<"\n  ┌─────────────────────────────────────────┐\n";
        cout<<"  │              MENU UTAMA                 │\n";
        cout<<"  ├─────────────────────────────────────────┤\n";
        cout<<"  │  [MANAJEMEN DATA]                       │\n";
        cout<<"  │   1. Set Status Maskapai                │\n";
        cout<<"  │   2. Tambah Penerbangan                 │\n";
        cout<<"  │   3. Cari Penerbangan                   │\n";
        cout<<"  │   4. Update Penerbangan                 │\n";
        cout<<"  │   5. Hapus Data Penerbangan             │\n";
        cout<<"  │   6. Tampilkan Penerbangan              │\n";
        cout<<"  ├─────────────────────────────────────────┤\n";
        cout<<"  │   7. Jadwal Keberangkatan (Queue)       │\n";
        cout<<"  │   8. Direktori Penerbangan (BST+N-ary)  │\n";
        cout<<"  │   9. Peta Rute Penerbangan (Graph)      │\n";
        cout<<"  │  10. Batalkan Perubahan Terakhir (Undo) │\n";
        cout<<"  │  11. Log Aktivitas Sistem               │\n";
        cout<<"  ├─────────────────────────────────────────┤\n";
        cout<<"  │   0. Keluar                             │\n";
        cout<<"  └─────────────────────────────────────────┘\n";
        cout<<"  Pilih: "; cin>>p;
        switch(p){
            case 1: s.setMaskapai();   break;
            case 2: s.tambah();        break;
            case 3: s.cari();          break;
            case 4: s.update();        break;
            case 5: s.hapus();         break;
            case 6: s.tampil();        break;
            case 7: s.tampilAntrian(); break;
            case 8: s.tampilBST();     break;
            case 9: s.tampilGraph();   break;
            case 10:s.undo();          break;
            case 11:s.tampilHistori(); break;
            case 0: cout<<"\n  Terima kasih. Program selesai.\n\n"; break;
            default:cout<<"  Menu tidak tersedia!\n";
        }
    } while(p!=0);
    return 0;
}