#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };
size_t* userIdArr = new size_t[userSize]{ 0,1,2 };
double* awardArr = new double [userSize] {};
double* fineArr = new double[userSize] {};

size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 16;
size_t minPass = 6;

bool isSetCreated = false;

std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;

void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"ID\t" << "Логин" << std::left << std::setw(maxLogin) << L"\tПароль"
			<< std::setw(maxPass) << L"\t\tРоль" << L"\tПродажи" << L"\t\tШтрафы" << L"\n\n";
		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) 
				<< loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t" 
				<< std::setw(12) << statusArr[i] << L"\t" << awardArr[i] 
				<< std::fixed << std::setprecision(2) << L"\t\t" << fineArr[i] << L"\n";
		}
	}
	
	if (mode == 1)
	{
		system("cls");

		std::wcout << L"ID\t" << "Логин" << std::left << std::setw(maxLogin) << L"\tПароль"
			<< std::setw(maxPass) << L"\t\tРоль" << L"\tПродажи" << L"\t\tШтрафы" << L"\n\n";
		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin)
				<< loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t"
				<< std::setw(12) << statusArr[i] << L"\t" << awardArr[i]
				<< std::fixed << std::setprecision(2) << L"\t\t" << fineArr[i] << L"\n";
		}
	}

}

void ChangeAccounts()
{
	std::wstring choose;

	if (!isSetCreated)
	{
		CreateSet();
	}

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\tРедактирование учётный записей\n\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers(); system("pause");
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
		}
		else if (choose == L"5")
		{
			ChangeFine();
		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\nВыход из редактора учётных записей\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}

	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;
	while (true)
	{
		while (true)
		{
			system("cls");
			std::wcout << L"Введите логин нового пользователя или \"exit\" для выхода: ";
			Getline(chooseLogin);
			if (chooseLogin == L"exit" || chooseLogin == L"Exit")
			{
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}

			if (CheckLogin(chooseLogin))
			{
				break;
			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Введите пароль нового пользователя или \"exit\" для выхода: ";
			Getline(choosePass);
			if (choosePass == L"exit" || choosePass == L"Exit")
			{
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}

			if (CheckPass(choosePass))
			{
				break;
			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода: ";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n\n";
			std::wcout << L"Ввод: ";
			Getline(chooseStatus);
			if (chooseStatus == L"exit" || chooseStatus == L"Exit")
			{
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}

			else if (chooseStatus == L"1")
			{
				chooseStatus = L"User";
				break;
			}
			else if (chooseStatus == L"2")
			{
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"Admin";
					break;
				}
				else
				{
					Err();
				}
			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Логин: " << chooseLogin << L"\n";
			std::wcout << L"Пароль: " << choosePass << L"\n";
			std::wcout << L"Роль: " << chooseStatus << L"\n\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Отмена\n\nВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				std::wcout << L"Cоздание учётной записи";
				for (size_t i = 0; i < 5; i++)
				{
					Sleep(500);
					std::wcout << L" .";
				}
				Sleep(500);

				ArrPushBack(userIdArr, userSize);
				ArrPushBack(loginArr, userSize);
				ArrPushBack(passArr, userSize);
				ArrPushBack(statusArr, userSize);
				ArrPushBack(fineArr, userSize);
				ArrPushBack(awardArr, userSize);
				userSize++;
				userIdArr[userSize - 1] = userSize - 1;
				loginArr[userSize - 1] = chooseLogin;
				passArr[userSize - 1] = choosePass;
				statusArr[userSize - 1] = chooseStatus;
				fineArr[userSize - 1] = 0.0;
				awardArr[userSize - 1] = 0.0;

				std::wcout << L"\n\nУчётная запись создана\n";
				Sleep(1500);
				break;

			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена создания новой учётной записи\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;
	
	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}
		else if (currentStatus == L"Admin")
		{
			ShowUsers(1);
		}
		else
		{
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения пароля\n\n";
			Sleep(1500);
			return;
		}

		if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err(); continue;
			}
		}
		else if (currentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err(); continue;
			}
		}
		else
		{
			continue;
		}

		system("cls");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Подтвердите новый пароль: ";
		Getline(verifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L"-----> " << newPass << L"\n\n";
				std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
				Getline(choose);

				if (choose == L"1")
				{
					std::wcout << L"Пароль успешно изменён\n\n";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}
				else if (choose == L"2")
				{
					std::wcout << L"Отмена изменения пароля\n";
					Sleep(1500);
					break;
				}
				else
				{
					Err();
				}
			}
		}
		else
		{
			Err();
		}
	}

}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;

	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции изменения роли\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода: ";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n\n";
					std::wcout << L"Ввод: ";
					Getline(chooseStatus);
					if (chooseStatus == L"exit" || chooseStatus == L"Exit")
					{
						std::wcout << L"Отмена создания учётной записи\n\n";
						Sleep(1500);
						return;
					}

					else if (chooseStatus == L"1")
					{
						chooseStatus = L"User";
						break;
					}
					else if (chooseStatus == L"2")
					{
						std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"Admin";
							break;
						}
						else
						{
							Err();
						}
					}
					else
					{
						Err();
					}
				}

				while (true)
				{
					system("cls");
					std::wcout << statusArr[id] << L"-----> " << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);

					if (choose == L"1")
					{
						std::wcout << L"Роль успешно изменена\n\n";
						statusArr[id] = chooseStatus;
						Sleep(1500);
						break;
					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена изменения роли\n";
						Sleep(1500);
						break;
					}
					else
					{
						Err();
					}
				}
			}
		}
	}
}

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;
	while (true)
	{
		ShowUsers(1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции изменения роли\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
			{
				std::wcout << L"Вы не можете удалить другого администратора\n\n";
				Sleep(1500);
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Удалить пользователя " << loginArr[id] << L" ?\n";
					std::wcout << L"\nВведите свой пароль или \"exit\" для выхода: ";
					Getline(pass);

					if (pass == L"exit" || pass == L"Exit")
					{
						std::wcout << L"Отмена удаления пользователя\n\n";
						Sleep(1500);
						break;
					}

					std::wcout << L"\nПодтвердите свой пароль или \"exit\" для выхода: ";
					Getline(verifyPass);

					if (pass == passArr[currentId] && pass == verifyPass)
					{
						std::wcout << L"Удаление пользователя";
						for (size_t i = 0; i < 5; i++)
						{
							Sleep(500);
							std::wcout << L" .";
						}
						Sleep(500);


						ArrDeleteByIndex(userIdArr, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(awardArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);
						userSize--;

						// йоу йоу йоу
						for (size_t i = 0; i < userSize; i++)
						{
							userIdArr[i] = i;
						}

						if (currentId > id)
						{
							currentId--;
						}

						std::wcout << L"\n\nАккаунт успешно удалён\n\n";
						Sleep(1500);
						if (userSize <= 1)
						{
							return;
						}
						break;
					}
					else
					{
						Err;
					}
				}
			}
		}
	}
}

void ChangeFine()
{
	std::wstring chooseId, chooseFine;
	int id = 0;
	double fine = 0.0;

	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции выдачи штрафа\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите сумму штрафа: ";
				Getline(chooseFine);
				if (IsNumber(chooseFine))
				{
					fine = std::stod(chooseFine);
					if (fine < 0 || fine > 20000 - fineArr[id])
					{
						Err();
					}
					else
					{
						std::wcout << L"Штраф успешно выдан\n";
						fineArr[id] += fine;
						Sleep(1200);
					}
				}
			}
		}
	}
}

void CreateSet()
	{
		for (wchar_t i = L'0'; i <= L'9'; i++)
		{
			loginSymbols.insert(i);
		}
		for (wchar_t i = L'0'; i <= L'Z'; i++)
		{
			loginSymbols.insert(i);
		}
		for (wchar_t i = L'a'; i <= L'z'; i++)
		{
			loginSymbols.insert(i);
		}
		for (wchar_t i = L'!'; i <= L'~'; i++)
		{
			passSymbols.insert(i);
		}
		isSetCreated = true;
	}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длины логина! Допустимо от " << minLogin << L" до " 
			<< maxLogin << L" символов\n\n";
		Sleep(1500);
		return false;
	}

	if (IsNotSame(login, loginArr, userSize))
	{
		std::wcout << L"Такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}

	int count = 0;
	for (size_t i = 0; i < login.size(); i++)
	{
		if (!loginSymbols.count(login[i]))
		{
			std::wcout << L"Некорректные символы в логине!\nДопустимые символы: A-Z, a-z, 0-9\n\n";
			Sleep(2000);
			return false;
		}
		if (std::iswdigit(login[i]) && count <= 4)
		{
			count++;
		}
	}

	if (count >= 4)
	{
		return true;
	}
	else
	{
		std::wcout << L"Слишком мало буквенных символов! Минимум 4 символа верхнего или нижнего регистров\n\n";
		Sleep(1500);
		return false;
	}
}

bool CheckPass(const std::wstring& pass)
{

		if (pass.size() < minPass || pass.size() > maxPass)
		{
			std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass << L" до "
				<< maxPass << L" символов\n\n";
			Sleep(1500);
			return false;
		}

		int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;
		for (size_t i = 0; i < pass.size(); i++)
		{
			if (!passSymbols.count(pass[i]))
			{
				std::wcout << L"Некорректные символы в пароле!" << 
					L"\nДопустимые символы : A - Z, a - z, 0 - 9 и спец. символы\n\n";
				Sleep(2000);
				return false;
			}
			if (std::iswdigit(pass[i]) && numberCount <= 4)
			{
				numberCount++;
			}
			else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterCapCount <= 1)
			{
				letterCapCount++;
			}
			else if (pass[i] >= L'a' && pass[i] <= L'z' && letterCapCount <= 3)
			{
				letterCount++;
			}
			else 
			{
				symbolCount++;
			}
		}

		if (symbolCount > 0 && letterCount > 2 && letterCapCount > 0 && numberCount > 1)
		{
			return true;
		}
		else
		{
			std::wcout << L"Некорректный пароль! Минимальные требования: \n";
			std::wcout << L"Специальные символы - 1 и более\n";
			std::wcout << L"Нижний регистр букв - 3 и более\n";
			std::wcout << L"Верхний регистр букв - 1 и более\n";
			std::wcout << L"Цифры - 2 и более\n";
			Sleep(1500);
			return false;
		}

}