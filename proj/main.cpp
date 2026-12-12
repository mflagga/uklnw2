#include "decl.hpp"

int main(void){
    // wczytanie plikow
    double *dat11 = new double[4*369];
    double *dat19 = new double[3*720];
    readDat(dat11,"11.dat");
    readDat(dat19,"19.dat");

    std::ofstream nul;
    std::ofstream ENfile("EN.csv");
    std::ofstream ELfile("EL.csv");
    std::ofstream EVfile("EV.csv");
    std::ofstream psifile("psi.csv");

    double V0=100.0;
    int nmax=3;
    int nLV=2;

    for (int n=1;n<=nmax;n++){
        int Ne=80*n*n;
        double *x = new double[9*Ne];
        double *y = new double[9*Ne];
        int *brz = new int[9*Ne];
        int **nlg = new int*[Ne];
        for (int e=0;e<Ne;e++) nlg[e] = new int[9];
        int Nw=siatka(n,dat11,dat19,x,y,brz,nlg);
        std::cout<<"n="<<n<<"; Ne="<<Ne<<"; Nw="<<Nw<<'\n';

        double *d = new double[Nw];
        laplaceFull(Nw,Ne,x,y,brz,nlg,V0,d,n==1);

        if (n==nmax) schFull(Nw,Ne,x,y,brz,nlg,d,1.0,Ne,ENfile,psifile,n==1);
        else schFull(Nw,Ne,x,y,brz,nlg,d,1.0,Ne,ENfile,nul,n==1);

        if (n==nLV){
            for (double scale:{0.5,0.75,1.0,1.5,2.0}){
                schFull(Nw,Ne,x,y,brz,nlg,d,scale,200.0*scale,ELfile,nul,false);
            }
            double *dV = new double[Nw];
            for (int V:{25,50,100,200,400}){
                for (int i=0;i<Nw;i++) dV[i] = d[i]*V/V0;
                std::ofstream psiV("psiV"+std::to_string(V)+".csv");
                schFull(Nw,Ne,x,y,brz,nlg,dV,1.0,V,EVfile,psiV,false);
                psiV.close();
            }
            delete [] dV;
        }

        delete [] x;
        delete [] y;
        delete [] brz;
        for (int e=0;e<Ne;e++) delete [] nlg[e];
        delete [] nlg;
        delete [] d;
    }

    ENfile.close();
    ELfile.close();
    EVfile.close();
    psifile.close();
    delete [] dat11;
    delete [] dat19;

    // return zero
    return 0;
}
