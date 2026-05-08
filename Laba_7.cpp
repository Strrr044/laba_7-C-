#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;

//точное решение
double tochnoe(double x) {
	return 2.0 * (-13 + 2.0 * pow(x, 4)) / (19.0 * x);
}

int main() {
	setlocale(LC_ALL, "RU");
	//сетка
	int n = 30; //шаги
	double a = 1.0; //левая граница
	double b = 2.0; //правая граница
	double h = (b - a) / n; //сетка 

	//узлы сетки
	vector<double> x(n + 1);
	for (int i = 0; i <= n; i++)
		x[i] = a + i * h;

	//коэффициенты ( A_i, C_i, B_i)
	vector<double> A(n + 1), B(n + 1), C(n + 1);
	for (int i = 1; i < n; i++) {
		double xi = x[i];
		A[i] = 2.0 * xi * xi + xi * h;
		C[i] = 4.0 * xi * xi + 6.0 * h * h;
		B[i] = 2.0 * xi * xi - xi * h;

	}
	//прогоночнын коэффициенты
	vector<double> alpha(n + 1), beta(n + 1);

	// Левое ГУ
	alpha[0] = 1.0;
	beta[0] = -2.0 * h;

	// Прямой ход: считаем alpha[i], beta[i] для i = 1..n-1
	for (int i = 1; i < n; i++) {
		double znam = A[i] * alpha[i - 1] - C[i];
		alpha[i] = -B[i] / znam;
		beta[i] = -A[i] * beta[i - 1] / znam;
	}
	// --- Обратный ход ---
	vector<double> y(n + 1);

	// Правое ГУ: y(2) = 1
	y[n] = 1.0;

	// Обратная подстановка: y[i] = alpha[i]*y[i+1] + beta[i]
	for (int i = n - 1; i >= 0; i--)
		y[i] = alpha[i] * y[i + 1] + beta[i];

	// --- Запись в файл ---
	ofstream fout("solution.txt");
	fout << fixed << setprecision(6);
	fout << setw(5) << "#"
		<< setw(10) << "x"
		<< setw(18) << "Числен. реш."
		<< setw(18) << "Точное реш."
		<< setw(18) << "Погрешность" << "\n";

	for (int i = 0; i <= n; i++) {
		double ex = tochnoe(x[i]);
		double err = fabs(y[i] - ex); //погр
		fout << setw(5) << i
			<< setw(10) << x[i]
			<< setw(18) << y[i]
			<< setw(18) << ex
			<< setw(18) << err << "\n";
	}
	fout.close();

	cout << "Результат записан в solution.txt\n";
	return 0;
}
