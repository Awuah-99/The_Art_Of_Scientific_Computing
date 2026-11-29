/* Utility function for Numerical recipes C examples */
#include <stdio.h>
#include <stdlib.h>

#include "nrutil.h"

void nrerror(char const* error_text)
{
	fputs("Numerical Recipe run-time error...\n", stderr);
	fprintf(stderr, "%s\n", error_text);
	fputs("... now exiting to system...\n", stderr);
	exit(EXIT_FAILURE);
}

float* vector(int nl, int nh)
{
	float* v = nullptr;
	v = malloc((size_t)(nh - nl + 1) * sizeof(*v));
	if (v == nullptr){
		nrerror("allocation failure in vector()");
	}
	return v - nl;
}

int* ivector(int nl, int nh)
{
	int* v = nullptr;
	v = malloc((size_t)(nh -nl + 1) * sizeof(*v));
	if (v == nullptr){
		nrerror("allocation failure in ivector()");
	}
	return v - nl;
}

double* dvector(int nl, int nh)
{
	double* v = nullptr;
	v = malloc((size_t)(nh - nl + 1) * sizeof(*v));
	if (v == nullptr){
		nrerror("allocation failure in dvector()");
	}
	return v - nl;
}

float** matrix(int nrl, int nrh, int ncl, int nch)
{
	int i;
	float** m = nullptr;
	m = malloc((size_t)(nrh - nrl + 1) * sizeof(**m));
	if (m == nullptr){
		nrerror("allocation failure 1 in matrix()");
	}
	m -= nrl;

	for (i = nrl; i <= nrh; ++i){
		m[i] = malloc((size_t)(nch - ncl + 1) * sizeof(*m));
		if (m[i] == nullptr){
			nrerror("allocation failure 2 in matrix()");
		}
		m[i] -= ncl;
	}
	return m;
}

double** dmatrix(int nrl, int nrh, int ncl, int nch)
{
	int i;
	double** m = nullptr;
	m = malloc((size_t)(nrh - nrl + 1) * sizeof(**m));
	if (m == nullptr){
		nrerror("allocation failure 1 in dmatrix()");
	}
	m -= nrl;
	
	for (i = nrl; i <= nrh; ++i){
		m[i] = malloc((size_t)(nch - ncl + 1) * sizeof(*m));
		if (m[i] == nullptr){
			nrerror("allocation failure 2 in dmatrix()");
		}
		m[i] -= ncl;
	}
	return m;
}

int** imatrix(int nrl, int nrh, int ncl, int nch)
{
	int i;
	int** m = nullptr;
	m = malloc((size_t)(nrh - nrl + 1) * sizeof(**m));
	if (m == nullptr){
		nrerror("allocation failure 1 in matrix()");
	}
	m -= nrl;

	for (i = nrl; i <= nrh; ++i){
		m[i] = malloc((size_t)(nch - ncl +1) * sizeof(*m));
		if (m[i] == nullptr){
			nrerror("allocation failure 2 in imatrix()");
		}
		m[i] -= ncl;
	}
	return m;
}

float** submatrix(float** a, int oldrl, int oldrh, int oldcl, [[maybe_unused]] int oldch,
		int newrl, int newcl)
{
	int i, j;
	float** m = nullptr;

	m = malloc((size_t)(oldrh - oldrl + 1) * sizeof(**m));
	if (m == nullptr){
		nrerror("allocation failure in submatrix()");
	}
	m -= newrl;

	for (i = oldrl, j = newrl; i <= oldrh; ++i, ++j){
		m[j] = a[i] + oldcl - newcl;
	}
	return m;
}

void free_vector(float* v, int nl,[[maybe_unused]] int nh)
{
	free(v + nl);
}

void free_ivector(int* v, int nl, [[maybe_unused]] int nh)
{
	free(v + nl);
}

void free_dvector(double* v, int nl, [[maybe_unused]] int nh)
{
	free(v + nl);
}

void free_matrix(float** m, int nrl, int nrh, int ncl, [[maybe_unused]] int nch)
{
	int i;
	for (i = nrh; i >= nrl; --i){
		free(m[i] + ncl);
	}
	free(m + nrl);
}

void free_dmatrix(double** m, int nrl, int nrh, int ncl, [[maybe_unused]] int nch)
{
	int i;
	for (i = nrh; i >= nrl; --i){
		free(m[i] + ncl);
	}
	free(m + nrl);
}

void free_imatrix(int** m, int nrl, int nrh, int ncl, [[maybe_unused]] int nch)
{
	int i;
	for (i = nrh; i >= nrl; --i ){
		free(m[i] + ncl);
	}
	free(m + nrl);
}

void free_submatrix(float** b, [[maybe_unused]] int nrl,
	   	[[maybe_unused]] int nrh, [[maybe_unused]] int ncl, [[maybe_unused]] int nch)
{
	free(b + nrl);
}

float** convert_matrix(float* a, int nrl, int nrh, int ncl, int nch)
{
	int i, j, nrow, ncol;
	float** m;

	nrow = nrh - nrl + 1;
	ncol = nch - ncl + 1;
	m = malloc((size_t)(nrow) * sizeof(**m));
	if (m == nullptr){
		nrerror("allocation failure in convert_matrix()");
	}
	m -= nrl;
	for (i = 0, j = nrl; i <= nrow - 1; ++i, ++j){
		m[j] = a + ncol * i - ncol;
	}
	return m;
}

void free_convert_matrix(float** b, int nrl, [[maybe_unused]] int nrh,
	   	[[maybe_unused]] int ncl, [[maybe_unused]] int nch)
{
	free(b + nrl);
}


