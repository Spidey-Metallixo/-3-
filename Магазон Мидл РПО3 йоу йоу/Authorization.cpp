#include "Authorization.hpp"

void Start()
{
	srand(time(NULL));
	while (true)
	{
		if (Login())
		{
			if (currentStatus == L"SuperAdmin")
			{
				CreateStorage();
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				CreateStorage();
				AdminMenu();
			}
			else if (currentStatus == L"User")
			{
				CreateStorage();
				UserMenu();
			}
			else
			{
				std::wcerr << L"_CURRENT_STATUS_LOGIN_ERROR_";
			}
		}
		else
		{
			system("cls");
			std::wcout << L"\n\n\n\t\t\tВсего доброго!";
			Sleep(1000);
			break;
		}
	}
}

bool Login()
{
	std::wstring login, pass;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\t\tДобро пожаловать!";
		std::wcout << L"\n\n\t\tMusic Mayhem\n\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";
		Getline(login);
		if (login == L"exit" || login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			Getline(pass);
			for (size_t i = 0; i < userSize; i++)
			{
				if (login == loginArr[i] && pass == passArr[i])
				{
					std::wcout << L"\nДобро пожаловать " << loginArr[i] << L"\n";
					std::wcout << L"\nВаш уровень доступа: " << statusArr[i] << L"\n";
					currentId = userIdArr[i];
					currentStatus = statusArr[i];
					Sleep(1500);
					return true;
				}
			}
			std::wcout << L"Неверный логин или пароль. Повторите попытку\n\n";
			Sleep(1500);
		}
	}
}

void SuperAdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\tМеню Супер Администратора\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товары\n";
		std::wcout << L"5 - Изменить цены\n";
		std::wcout << L"6 - Редактировать склад\n";
		std::wcout << L"7 - Редактирование сотрудников\n";
		std::wcout << L"8 - Отчёт о прибыли\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1" && sizeSt > 0)
		{

		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5" && sizeSt > 0)
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccounts();
		}
		else if (choose == L"8")
		{
			ShowIncome();
		}
		else if (choose == L"0")
		{
			if (Logout())
			{
				break;
			}
		}
		else
		{
			Err();
		}
	}
}

bool Logout()
{
	std::wstring choose;
	while (true)
	{
		system("cls");
		std::wcout << L"Для выхода введите свой пароль или \"exit\" для возврата в меню: ";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			return false;
		}
		else if (choose == passArr[currentId] || choose == passArr[0])
		{
			return true;
		}
		else
		{
			Err();
		}
	}
}

void AdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\tМеню Администратора\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товары\n";
		std::wcout << L"5 - Редактирование сотрудников\n";
		std::wcout << L"6 - Отчёт о прибыли\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1" && sizeSt > 0)
		{

		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5")
		{
			ChangeAccounts();
		}
		else if (choose == L"6")
		{
			ShowIncome();
		}
		else if (choose == L"0")
		{
			if (Logout())
			{
				break;
			}
		}
		else
		{
			Err();
		}
	}
}

void userMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\tМеню Сотрудника\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Отчёт о прибыли\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1" && sizeSt > 0)
		{
			Selling();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3")
		{
			ShowIncome();
		}
		else if (choose == L"0")
		{
			if (Logout())
			{
				break;
			}
		}
		else
		{
			Err();
		}
	}
}