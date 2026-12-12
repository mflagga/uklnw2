#include "decl.hpp"

void laplaceFull(int Nw, int Ne, double *x, double *y, int *brz, int **nlg, double V, double *d, bool zapis){
    // lokalna macierz laplasjanu
    double t[9][9];
    for (int j=0;j<9;j++){
        for (int i=0;i<9;i++){
            t[j][i] = kwGaussT(j+1,i+1);
        }
    }
    if (zapis) wypiszMacierz("macierz laplasjanu",t,1.0);

    // macierz globalna
    double **Tprawd = new double*[Nw];
    for (int i=0;i<Nw;i++) Tprawd[i] = new double[Nw]{};
    double *pprawd = new double[Nw]{};
    for (int e=0;e<Ne;e++){
        for (int i1=0;i1<9;i1++){
            for (int i2=0;i2<9;i2++){
                Tprawd[nlg[e][i1]][nlg[e][i2]] += t[i1][i2];
            }
        }
    }

    // warunki brzegowe
    double ydol=-50.0;
    double ygora=0.0;
    for (int i=0;i<Nw;i++){
        if (brz[i]){
            for (int j=0;j<Nw;j++) Tprawd[i][j]=0.0;
            Tprawd[i][i]=1.0;
            if (brz[i]==1) pprawd[i]=V*(y[i]-ydol)/(ygora-ydol);
            else if (brz[i]==2) pprawd[i]=0.0;
            else if (brz[i]==3) pprawd[i]=V;
        }
    }

    // rozwiazanie Td=p
    LUsolve(Tprawd,d,pprawd,Nw);

    if (zapis){
        // zapisanie
        std::ofstream dfile("d.csv"); dfile<<std::setprecision(10);
        for (int i=0;i<Nw;i++){
            dfile<<i+1<<','<<x[i]<<','<<y[i]<<','<<d[i]<<'\n';
        }
        dfile.close();
        // potencjal
        std::ofstream pot("pot.csv");
        int Nxi=11;
        double xi1, xi2;
        for (int e=0;e<Ne;e++){
            for (int i=0;i<Nxi;i++){
                xi1=-1.0+i*2.0/(Nxi-1);
                for (int j=0;j<Nxi;j++){
                    xi2=-1.0+j*2.0/(Nxi-1);
                    pot<<xodxi(xi1,xi2,x,nlg[e])<<','<<xodxi(xi1,xi2,y,nlg[e])<<','<<uodxi(xi1,xi2,d,nlg[e])<<'\n';
                }
            }
        }
        pot.close();
        // przekroje
        double a=x[nlg[0][1]]-x[nlg[0][0]];
        przekrojY(ydol+a,Ne,x,y,nlg,d,"pYa.csv");
        przekrojY(ydol+2.0*a,Ne,x,y,nlg,d,"pY2a.csv");
        przekrojX(0.0,Ne,x,y,nlg,d,"pX0.csv");
        przekrojX(9.0,Ne,x,y,nlg,d,"pX9.csv");
        przekrojX(50.0,Ne,x,y,nlg,d,"pX50.csv");
        przekrojX(90.0,Ne,x,y,nlg,d,"pX90.csv");
    }

    for (int i=0;i<Nw;i++) delete [] Tprawd[i];
    delete [] Tprawd;
    delete [] pprawd;
}

void schFull(int Nw, int Ne, double *x, double *y, int *brz, int **nlg, double *d, double scale, double par, std::ofstream &Efile, std::ofstream &psifile, bool wypisz){
    // preliczniki
    double bohr_to_nm=0.05292;
    double nm_to_bohr=1.0/bohr_to_nm;
    double hartree_to_meV=27211.6;
    double meV_to_hartree=1.0/hartree_to_meV;
    double m=0.067;
    
    double he=scale*(x[nlg[0][1]]-x[nlg[0][0]])*nm_to_bohr;

    double s[9][9];
    double k[9][9];
    double v[9][9];
    for (int j=0;j<9;j++){
        for (int i=0;i<9;i++){
            s[j][i] = he*he/4.0*kwGaussS(j+1,i+1);
            k[j][i] = 1.0/(2.0*m)*kwGaussT(j+1,i+1);
        }
    }
    if (wypisz){
        wypiszMacierz("macierz przekrywania",s,bohr_to_nm*bohr_to_nm);
        wypiszMacierz("macierz energii kinetycznej",k,hartree_to_meV*bohr_to_nm*bohr_to_nm);
    }

    // macierze globalne
    double **Hprawd = new double*[Nw];
    double **Sprawd = new double*[Nw];
    for (int i=0;i<Nw;i++){
        Hprawd[i] = new double[Nw]{};
        Sprawd[i] = new double[Nw]{};
    }
    for (int e=0;e<Ne;e++){
        // lokalna macierz energii potencjalnej
        for (int j=0;j<9;j++){
            for (int i=0;i<9;i++){
                v[j][i] = he*he/4.0*kwGaussV(j+1,i+1,d,nlg[e])*meV_to_hartree;
            }
        }
        if (wypisz && e==0) wypiszMacierz("macierz energii potencjalnej",v,hartree_to_meV*bohr_to_nm*bohr_to_nm);
        for (int i1=0;i1<9;i1++){
            for (int i2=0;i2<9;i2++){
                Sprawd[nlg[e][i1]][nlg[e][i2]] += s[i1][i2];
                Hprawd[nlg[e][i1]][nlg[e][i2]] += k[i1][i2]+v[i1][i2];
            }
        }
    }

    // warunki brzegowe
    int Nb=0;
    for (int i=0;i<Nw;i++){
        if (brz[i]){
            for (int j=0;j<Nw;j++){
                Hprawd[i][j]=0.0;
                Hprawd[j][i]=0.0;
                Sprawd[i][j]=0.0;
                Sprawd[j][i]=0.0;
            }
            Hprawd[i][i]=-1410.0*meV_to_hartree;
            Sprawd[i][i]=1.0;
            Nb++;
        }
    }

    // rozwiazanie Hc=ESc
    double **c = new double*[Nw];
    for (int i=0;i<Nw;i++) c[i] = new double[Nw];
    double *E = new double[Nw];
    geneigsolve(Nw,Hprawd,Sprawd,c,E);

    // zapisanie energii (pomijamy Nb stanow -1410 meV z brzegu)
    Efile<<par;
    for (int i=Nb;i<Nb+10;i++){
        Efile<<','<<E[i]*hartree_to_meV;
    }
    Efile<<'\n';

    // zapisanie funkcji falowych 4 najnizszych stanow
    int Nxi=11;
    double xi1, xi2, psi;
    for (int e=0;e<Ne;e++){
        for (int i=0;i<Nxi;i++){
            xi1=-1.0+i*2.0/(Nxi-1);
            for (int j=0;j<Nxi;j++){
                xi2=-1.0+j*2.0/(Nxi-1);
                psifile<<scale*xodxi(xi1,xi2,x,nlg[e])<<','<<scale*xodxi(xi1,xi2,y,nlg[e]);
                for (int n=Nb;n<Nb+4;n++){
                    psi=0.0;
                    for (int a=0;a<9;a++){
                        psi += c[nlg[e][a]][n]*h(a+1,xi1,xi2);
                    }
                    psifile<<','<<psi/bohr_to_nm;
                }
                psifile<<'\n';
            }
        }
    }

    // czystki
    for (int i=0;i<Nw;i++){
        delete [] Hprawd[i];
        delete [] Sprawd[i];
        delete [] c[i];
    }
    delete [] Hprawd;
    delete [] Sprawd;
    delete [] c;
    delete [] E;
}
