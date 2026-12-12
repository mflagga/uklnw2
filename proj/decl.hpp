#ifndef DECL_HPP_
#define DECL_HPP_

#include <iostream>
#include <cmath>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_vector.h>
#include <gsl/gsl_linalg.h>
#include <gsl/gsl_eigen.h>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

void readDat(double *V, std::string path);
double q(int a, double xi);
double f(int a, double xi);
double h(int i, double xi1, double xi2);
double g(int i, double xi1, double xi2);
double dh(int i, int kier, double xi1, double xi2);
double xodxi(double xi1, double xi2, double *x, int *nlge);
double xiodx(double xx, double xLe, double xRe, double he);
double uodxi(double xi1, double xi2, double *u, int *nlge);
double kwGaussT(int j, int i);
double kwGaussS(int j, int i);
double kwGaussV(int j, int i, double *d, int *nlge);
int brzeg(double x, double y);
int siatka(int n, double *dat11, double *dat19, double *x, double *y, int *brz, int **nlg);
void przekrojX(double x0, int Ne, double *x, double *y, int **nlg, double *d, const std::string &plik);
void przekrojY(double y0, int Ne, double *x, double *y, int **nlg, double *d, const std::string &plik);
void wypiszMacierz(const std::string &nazwa, double A[][9], double fak);
void LUsolve(double **A, double *x, double *b, int n);
double bilinf(int n, double *u, double **A, double *v);
void geneigsolve(int N, double **H, double **S, double **c, double *E);
void laplaceFull(int Nw, int Ne, double *x, double *y, int *brz, int **nlg, double V, double *d, bool zapis);
void schFull(int Nw, int Ne, double *x, double *y, int *brz, int **nlg, double *d, double scale, double par, std::ofstream &Efile, std::ofstream &psifile, bool wypisz);

#endif
