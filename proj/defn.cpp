#include "decl.hpp"

void readDat(double *V, std::string path){
    std::ifstream file(path);
    std::string line;
    std::string cell;

    int k=0;
    std::getline(file,line);
    while (std::getline(file,line)){
        std::stringstream ss(line);
        while (ss>>cell){
            V[k] = std::stod(cell);
            k++;
        }
    }
}

double q(int a, double xi){
    if (a==1){
        return 0.5*(xi*(xi-1.0));
    }
    else if (a==2){
        return (1.0-xi)*(1.0+xi);
    }
    else if (a==3){
        return 0.5*(xi*(xi+1.0));
    }
    else return 0.0;
}

double f(int a, double xi){
    if (a==1){
        return 0.5*(1.0-xi);
    }
    else if (a==2){
        return 0.5*(1.0+xi);
    }
    else return 0.0;
}

double h(int i, double xi1, double xi2){
    int a1[9]={1,3,1,3,2,3,1,2,2};
    int a2[9]={1,1,3,3,1,2,2,3,2};
    return q(a1[i-1],xi1)*q(a2[i-1],xi2);
}

double g(int i, double xi1, double xi2){
    int a1[4]={1,2,1,2};
    int a2[4]={1,1,2,2};
    return f(a1[i-1],xi1)*f(a2[i-1],xi2);
}

double dh(int i, int kier, double xi1, double xi2){
    double D=1e-3;
    if (kier==1){
        return (h(i,xi1+D,xi2)-h(i,xi1-D,xi2))/(2.0*D);
    }
    else if (kier==2){
        return (h(i,xi1,xi2+D)-h(i,xi1,xi2-D))/(2.0*D);
    }
    else return 0.0;
}

double xodxi(double xi1, double xi2, double *x, int *nlge){
    double s{};
    for (int i=0;i<4;i++){
        s += x[nlge[i]]*g(i+1,xi1,xi2);
    }
    return s;
}

double xiodx(double xx, double xLe, double xRe, double he){
    return (xx-0.5*(xLe+xRe))*2.0/he;
}

double uodxi(double xi1, double xi2, double *u, int *nlge){
    double s{};
    for (int i=0;i<9;i++){
        s += u[nlge[i]]*h(i+1,xi1,xi2);
    }
    return s;
}

double kwGaussT(int j, int i){
    double S{};
    double xi[4]={
        -std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0)),
        -std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0))
    };
    double w[4]={
        (18.0+std::sqrt(30.0))/36.0,
        (18.0+std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0
    };
    for (int l=0;l<4;l++){
        for (int n=0;n<4;n++){
            S += w[l]*w[n]*(dh(j,1,xi[l],xi[n])*dh(i,1,xi[l],xi[n])+dh(j,2,xi[l],xi[n])*dh(i,2,xi[l],xi[n]));
        }
    }
    return S;
}

double kwGaussS(int j, int i){
    double S{};
    double xi[4]={
        -std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0)),
        -std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0))
    };
    double w[4]={
        (18.0+std::sqrt(30.0))/36.0,
        (18.0+std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0
    };
    for (int l=0;l<4;l++){
        for (int n=0;n<4;n++){
            S += w[l]*w[n]*h(j,xi[l],xi[n])*h(i,xi[l],xi[n]);
        }
    }
    return S;
}

double kwGaussV(int j, int i, double *d, int *nlge){
    double S{};
    double xi[4]={
        -std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0-2.0/7.0*std::sqrt(6.0/5.0)),
        std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0)),
        -std::sqrt(3.0/7.0+2.0/7.0*std::sqrt(6.0/5.0))
    };
    double w[4]={
        (18.0+std::sqrt(30.0))/36.0,
        (18.0+std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0,
        (18.0-std::sqrt(30.0))/36.0
    };
    for (int l=0;l<4;l++){
        for (int n=0;n<4;n++){
            S += w[l]*w[n]*uodxi(xi[l],xi[n],d,nlge)*h(j,xi[l],xi[n])*h(i,xi[l],xi[n]);
        }
    }
    return S;
}

int brzeg(double x, double y){
    double eps=1e-6;
    // 0 srodek; 1 boki x; 2 dol; 3 gora
    if (std::abs(y+50.0)<eps) return 2;
    else if (std::abs(std::abs(x)-100.0)<eps && y<0.0) return 1;
    else if (std::abs(y)<eps && std::abs(x)>25.0-eps) return 3;
    else if (std::abs(std::abs(x)-25.0)<eps && y>-eps) return 3;
    else if (std::abs(y-50.0)<eps) return 3;
    else return 0;
}

int siatka(int n, double *dat11, double *dat19, double *x, double *y, int *brz, int **nlg){
    int Nw=369;
    int Ne0=80;
    for (int i=0;i<Nw;i++){
        x[i] = dat11[4*i+1];
        y[i] = dat11[4*i+2];
        brz[i] = (int)dat11[4*i+3];
    }
    
    int **nlg0 = new int*[Ne0];
    for (int e=0;e<Ne0;e++) nlg0[e] = new int[9];
    for (int k=0;k<9*Ne0;k++){
        nlg0[(int)dat19[3*k]-1][(int)dat19[3*k+1]-1] = (int)dat19[3*k+2]-1;
    }
    double xi1w[9]={-1.0,1.0,-1.0,1.0,0.0,1.0,-1.0,0.0,0.0};
    double xi2w[9]={-1.0,-1.0,1.0,1.0,-1.0,0.0,0.0,1.0,0.0};
    double eps=1e-6;
    double xi1, xi2, xx, yy;
    int e, k;
    for (int e0=0;e0<Ne0;e0++){
        for (int r=0;r<n;r++){
            for (int p=0;p<n;p++){
                e = e0*n*n+r*n+p;
                for (int i=0;i<9;i++){
                    xi1 = -1.0+(2.0*p+1.0+xi1w[i])/n;
                    xi2 = -1.0+(2.0*r+1.0+xi2w[i])/n;
                    xx = xodxi(xi1,xi2,x,nlg0[e0]);
                    yy = xodxi(xi1,xi2,y,nlg0[e0]);
                    // szukanie wezla o tym polozeniu
                    k=0;
                    while (k<Nw && (std::abs(x[k]-xx)>eps || std::abs(y[k]-yy)>eps)) k++;
                    // nowy wezel
                    if (k==Nw){
                        x[Nw] = xx;
                        y[Nw] = yy;
                        brz[Nw] = brzeg(xx,yy);
                        Nw++;
                    }
                    nlg[e][i] = k;
                }
            }
        }
    }
    
    for (int e0=0;e0<Ne0;e0++) delete [] nlg0[e0];
    delete [] nlg0;
    return Nw;
}

void przekrojX(double x0, int Ne, double *x, double *y, int **nlg, double *d, const std::string &plik){
    std::ofstream plk(plik);
    int Nxi=51;
    double xi1, xi2, xL, xR, he;
    for (int e=0;e<Ne;e++){
        xL = x[nlg[e][0]];
        xR = x[nlg[e][1]];
        he = xR-xL;
        if (x0>=xL && x0<xR){
            xi1 = xiodx(x0,xL,xR,he);
            for (int i=0;i<Nxi;i++){
                xi2 = -1.0+i*2.0/(Nxi-1);
                plk<<xodxi(xi1,xi2,y,nlg[e])<<','<<uodxi(xi1,xi2,d,nlg[e])<<'\n';
            }
        }
    }
    plk.close();
}

void przekrojY(double y0, int Ne, double *x, double *y, int **nlg, double *d, const std::string &plik){
    std::ofstream plk(plik);
    int Nxi=51;
    double xi1, xi2, yL, yR, he;
    for (int e=0;e<Ne;e++){
        yL = y[nlg[e][0]];
        yR = y[nlg[e][2]];
        he = yR-yL;
        if (y0>=yL && y0<yR){
            xi2 = xiodx(y0,yL,yR,he);
            for (int i=0;i<Nxi;i++){
                xi1 = -1.0+i*2.0/(Nxi-1);
                plk<<xodxi(xi1,xi2,x,nlg[e])<<','<<uodxi(xi1,xi2,d,nlg[e])<<'\n';
            }
        }
    }
    plk.close();
}

void wypiszMacierz(const std::string &nazwa, double A[][9], double fak){
    std::cout<<nazwa<<":\n";
    for (int i=0;i<9;i++){
        for (int j=0;j<9;j++){
            std::cout<<std::setw(12)<<A[i][j]*fak;
        }
        std::cout<<'\n';
    }
}

void LUsolve(double **A, double *x, double *b, int n){
    gsl_matrix *Agsl = gsl_matrix_alloc(n,n);
    gsl_vector *xgsl= gsl_vector_alloc(n);
    gsl_vector *bgsl=gsl_vector_alloc(n);
    gsl_permutation *p = gsl_permutation_alloc(n);
    int signum;
    for (int i=0;i<n;i++){
        gsl_vector_set(bgsl,i,b[i]);
        for (int j=0;j<n;j++){
            gsl_matrix_set(Agsl,i,j,A[i][j]);
        }
    }
    gsl_linalg_LU_decomp(Agsl,p,&signum);
    gsl_linalg_LU_solve(Agsl,p,bgsl,xgsl);
    for (int i=0;i<n;i++){
        x[i] = gsl_vector_get(xgsl,i);
    }
    gsl_permutation_free(p);
    gsl_vector_free(bgsl);
    gsl_vector_free(xgsl);
    gsl_matrix_free(Agsl);
}

double bilinf(int n, double *u, double **A, double *v){
    double *temp=new double[n]{};
    double temp2=0.0;
    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            temp[i] += A[i][j]*v[j];
        }
        temp2 += u[i]*temp[i];
    }
    delete [] temp;
    return temp2;
}
