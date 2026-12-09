#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = rand() % 5000 + 10000;

void Selling()
{
	std::wstring chooseId, chooseCount;
	int id = 0;
	bool isSellingBegin = false;

	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit" && !isSellingBegin)
		{
			std::wcout << L"Выход без покупок\n\n";
			system("pause");
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{

		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для покупки или \"0\" для выбора другого товара: ";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcout << L"Отмена\n";
					Sleep(500);
				}
				else if (IsNumber(chooseCount))
				{

				}
			}
		}
	}
}
