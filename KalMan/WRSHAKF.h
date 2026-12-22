#pragma once
#include "Matrix.h"
#include "Vector.h"
#include <functional>
#include <vector>
#include <fstream>
#include "Measure.h"
#include <array>
class WRSHAKF
{
	Vector<double> x, z;
	Matrix<double> A,H,P,Q,R;
	double a = 1;// -0.8448000000000000;
	IMesuarments<double> *measurments;
	std::function<Vector<double>(double)> true_fun;
	double b = 0.98; // forgetting coeff
	double Xi = 6.63;
	double c = 1.2;
public:
	WRSHAKF(IMesuarments<double> *measurments, std::function<Vector<double>(double)> true_fun) : measurments(measurments), true_fun(true_fun)
	{
		x = Vector<double>(std::move(std::vector<double>{ 0,0,0 }));
		z = Vector<double>(std::vector<double>{ 0, 0, 0 });
		A = a*Matrix<double>::GenI(3);
		H = Matrix<double>::GenI(3);
		P = Matrix<double>::GenI(3);
		Q = 1e-5 * Matrix<double>::GenI(3);
		R = 1e-4 * Matrix<double>::GenI(3);
	}

	void calc()
	{
		Vector<double> XPreq;
		Vector<double> e;
		Matrix<double> PPreq;
		Matrix<double> S, K;
		std::vector<Vector<double>> results;
		std::vector<Vector<double>> noisyResult;
		std::vector<Vector<double>> rawResult;
		std::vector<double> timestamps;
		#ifdef _DEBUG
			std::ofstream log("log.txt");
		#endif // _DEBUG

		for(size_t i = 0; i < measurments->GetAmount(); i++)
		{
			#ifdef _DEBUG
						try{
			#endif // _DEBUG

			//prediction
			XPreq = A * x;
			PPreq = A * P * A.transpose() + Q;

			//correction
			auto meas = measurments->Next();
			z = meas.second;


			rawResult.push_back(true_fun(meas.first));
			timestamps.push_back(meas.first);
			noisyResult.push_back(z);
			
			S = H * PPreq * H.transpose() + R;
			K = PPreq * H.transpose() * S.inverse();
			e = z - H * XPreq;
			x = XPreq + K * e;
			P = (Matrix<double>::GenI(3) - K * H) * PPreq;

			//adaptation
			double dde = (1.0 - pow(b, i + 1));
			double dk = (1.0 - b) / (1.0 - pow(b, i + 1));
			Matrix<double> Qsemi = (K * outerProduct(e,e) * K.transpose()).getDiag();

			Q = (1 - dk) * Q + dk * Qsemi;

			Vector<double> n = z - H * x;
			
			Matrix<double> Rsemi = (outerProduct(n, n) + H * P * H.transpose()).getDiag();

			for (size_t j = 0; j < 3; j++)
			{
				if (true)
				{
					double M2 = e[j] * e[j] / S[j][j];
					if (M2 > Xi)
					{
						double delta = std::abs(e[j]) / std::sqrt(S[j][j]);

						double lambda = (delta <= c)
							? 1.0
							: delta / c;

						R[j][j] = lambda * R[j][j];
					}
					else
					{
						R[j][j] = (1.0 - dk) * R[j][j] + dk * Rsemi[j][j];
					}
				}
				else
				{
					R[j][j] = (1.0 - dk) * R[j][j] + dk * Rsemi[j][j];
				}

			}
			

			double correction = K[0][0] * e[0];
			#ifdef _DEBUG
				log << "i: " << i
					<< "\te: " << e[0]
					<< "\tS: " << S[0][0]
					<< "\tn: " << n[0]
					<< "\tK: " << K[0][0]
					<< "\tCorr: " << correction
					<< "\tP: " << P[0][0]
					<< "\tQ: " << Q[0][0]
					<< "\tQsemi: " << Qsemi[0][0]
					<< "\tR: " << R[0][0]
					<< "\tRsemi: " << Rsemi[0][0]
					<< "\n";
			#endif
			results.push_back(x);
			#ifdef _DEBUG
						}
						catch(std::runtime_error e)
						{
							std::cout << i << e.what() << std::endl;
						}
			#endif // _DEBUG
		}

		#ifdef _DEBUG
			log.close();
		#endif

		std::ofstream fresult("est.csv");
		for (auto &a : results)
		{
			a.print(fresult);
		}
		fresult.close();
		std::ofstream fnresult("meas.csv");
		for (auto &a : noisyResult)
		{
			a.print(fnresult);
		}
		fnresult.close();
		std::ofstream frresult("true.csv");
		for (auto &a : rawResult)
		{
			a.print(frresult);
		}
		frresult.close();
		std::ofstream time("time.csv");
		for (auto &a : timestamps)
		{
			time << a << std::endl;
		}

		//ARMSE2
		std::array<double, 3> deltasi = {0,0,0};
		double deltasicom = 0;
		for(size_t i = 0; i < results.size();i++)
		{
			for(size_t j = 0; j < deltasi.size(); j++)
			{
				deltasi[j] += pow(rawResult[i][j] - results[i][j], 2);

			}
			deltasicom += (rawResult[i] - results[i]).selfscal();
		}

		for (size_t j = 0; j < deltasi.size(); j++)
		{
			deltasi[j] /= results.size();
		}
		deltasicom /= results.size();
		std::cout << "X: " << sqrt(deltasi[0]) << "  Y: " << sqrt(deltasi[1]) << "  Z: " << sqrt(deltasi[2]) << "  Com: " << sqrt(deltasicom);;
	}


};