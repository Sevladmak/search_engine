// Search_engine.cpp: определяет точку входа для консольного приложения.
#include <iostream>
#include <string>
#include <vector>
#include <map>

#include <exception>
#include <stdexcept>

#include "Parametres.h"
#include "Converter_json.h"
#include "Inverted_index.h"
#include "Search_server.h"

#ifdef TESTING
#include "gtest/gtest.h"
#endif

using namespace std;

#ifdef TESTING
// Список тестов в случае сборки вида TESTING.

// Тестовая функция для проверки InvertedIndex.
void TestInvertedIndexFunctionality(const vector<string>& docs, const vector<string>& requests, const std::vector<vector<Entry>>& expected)
{
	std::vector<std::vector<Entry>> result;
	InvertedIndex idx;
	idx.UpdateDocumentBase(docs);
	
	for(auto& request: requests)
	{
		std::vector<Entry> word_count = idx.GetWordCount(request);
		result.push_back(word_count);
	}
	
	ASSERT_EQ(result, expected);
}

// Тестирование класса InvertedIndex.

TEST(TestCaseInvertedIndex, TestBasic1)
{
	const vector<string> docs ={"london is the capital of great britain", "bigben is the nickname for the Great bell of the striking clock"};
	const vector<string> requests ={ "london","the" };
	const vector<vector<Entry>> expected ={ {{0,1}}, {{0,1},{1,3}} };
	
	TestInvertedIndexFunctionality(docs,requests,expected);
}

TEST(TestCaseInvertedIndex,TestBasic2)
{
	const vector<string> docs ={ "milk milk milk milk water water water","milk water water",
					"milk milk milk milk milk water water water water water","americano cappucchino" };
	const vector<string> requests ={"milk","water","cappucchino"};
	const vector<vector<Entry>> expected =
	{ { {0,4},{1,1},{2,5} },{ {0,3},{1,2},{2,5} },{ {3,1} } };
	
	TestInvertedIndexFunctionality(docs,requests,expected);
}

TEST(TestCaseInvertedIndex,TestInvertedIndexMissingWord)
{
	const vector<string> docs ={ "abcdefghijkl","statement" };
	const vector<string> requests ={"m","statement"};
	const vector<vector<Entry>> expected ={ { },{ {1,1} } };

	TestInvertedIndexFunctionality(docs,requests,expected);
}

// Тестирование класса SearchServer.

TEST(TestCaseSearchServer, TestSimple)
{ 
	const vector<string> docs = { "milk milk milk milk water water water", "milk water water",
		"milk milk milk milk milk water water water water water", "americano cappuccino" };
		const vector<string> request = {"milk water", "sugar"};
		const std::vector<vector<RelativeIndex>> expected = {
		{ {2, 1}, {0, 0.7}, {1, 0.3} }, { } };

	InvertedIndex idx;
	idx.UpdateDocumentBase(docs);

	SearchServer srv = SearchServer(idx, 5);

	std::vector<vector<RelativeIndex>> result = srv.search(request);

	ASSERT_EQ(result, expected);
}

TEST(TestCaseSearchServer, TestTop5)
{ 
	const vector<string> docs = {
		"london is the capital of great britain",
		"paris is the capital of france",
		"berlin is the capital of germany",
		"rome is the capital of italy",
		"madrid is the capital of spain",
		"lisboa is the capital of portugal",
		"bern is the capital of switzerland",
		"moscow is the capital of russia",
		"kiev is the capital of ukraine",
		"minsk is the capital of belarus",
		"astana is the capital of kazakhstan",
		"beijing is the capital of china",
		"tokyo is the capital of japan",
		"bangkok is the capital of thailand",
		"welcome to moscow the capital of russia the third rome",
		"amsterdam is the capital of netherlands",
		"helsinki is the capital of finland",
		"oslo is the capital of norway",
		"stockholm is the capital of sweden",
		"riga is the capital of latvia",
		"tallinn is the capital of estonia",
		"warsaw is the capital of poland"
		};

	const vector<string> request ={"moscow is the capital of russia"};

	const std::vector<vector<RelativeIndex>> expected = {
		{
		{7,1},
		{14,1},
		// Все остальные документы имеют одинаковую релевантность для данного запроса,
		// поэтому любая выборка трех из них подходит условиям теста.
		//{0,0.666666687},
		//{1,0.666666687},
		//{2,0.666666687}
		{11,0.666666687},
		{21,0.666666687},
		{20,0.666666687}
		}
	};

	InvertedIndex idx;
	idx.UpdateDocumentBase(docs);

	SearchServer srv = SearchServer(idx, 5);

	std::vector<vector<RelativeIndex>> result = srv.search(request);

	ASSERT_EQ(result,expected);
}

#else
// Пользовательская функция преобразования типов из std::vector<std::vector<RelativeIndex>> в std::vector<std::vector<std::pair<int,float>>>
// Входной параметр: вектор векторов типа std::vector<std::vector<RelativeIndex>>.
// Возвращает преобразованный вектор векторов типа std::vector<std::vector<std::pair<int,float>>>.
std::vector<std::vector<std::pair<int,float>>> changeRItoPair(std::vector<std::vector<RelativeIndex>> vecAnswers)
{
	// Результат преобразования.
	std::vector<std::vector<std::pair<int,float>>> vecRes;
	vecRes.clear();
	
	// Вектор пар int и float.
	std::vector<std::pair<int,float>> vecPairs;
	vecPairs.clear();

	// Итератор для взаимодействия с вектором из экземпляров структуры RelativeIndex.
	std::vector<RelativeIndex>::iterator itvecRI;

	// Перебираем элементы vecAnswers (вектора векторов экземпляров структуры RelativeIndex) и добавляем их в vecRes
	// - вектор векторов пар int и float, выполняя соответствующее преобразование.
	for(std::vector<std::vector<RelativeIndex>>::iterator it = vecAnswers.begin(); it != vecAnswers.end(); it++)
	{
		for(itvecRI = it->begin(); itvecRI != it->end(); itvecRI++)
		{
			vecPairs.push_back(std::pair<int,float>(static_cast<int>(itvecRI->doc_id),itvecRI->rank));
		}
		
		vecRes.push_back(vecPairs);

		vecPairs.clear();
	}

	// Возвращаем преобразованный вектор векторов.
	return vecRes;
}
#endif

// Основная функция приложения (точка входа).
int main(int argc, char** argv)
{
#ifdef TESTING
// Прохождение тестов с целью проверки классов приложения.
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
#else
// Рабочий вариант приложения.

	// Указатели на экземпляры классов ConverterJSON, InvertedIndex, SearchServer:
	ConverterJSON* ptrcj = nullptr;
	InvertedIndex* ptrii = nullptr;
	SearchServer* ptrss = nullptr;

	// Вектор с содержимым документов (текстовых файлов), по которым будет осуществляется поиск.
	std::vector<std::string> vecDocs;
	
	// Вектор - отсортированный список релевантных ответов для заданных запросов.
	// std::vector<std::vector<std::pair<int,float>>> vecRelAnswers;

	// std::string strOut; // Строка с сообщениями для пользователя.
	std::string strCommand = ""; // Команда пользователя.

	// Выполнение работы приложения.

	while (true)
	{	
		try
		{
			// Ввод команды пользователя.
			std::cout << "Input command (start, update, search, exit): ";
			std::cin >> strCommand;

			if (strCommand == START)
			{
				// Создаем объект ConverterJSON, если он еще не был создан.
				if (!ptrcj)
				{
					ptrcj = new ConverterJSON();		

					if(!ptrcj)
					{
						// Отрабатываем ситуацию, если память под объект не выделилась.
						// Выбрасываем исключение.
						//throw std::bad_alloc(strOut.c_str());
						throw std::bad_alloc();
					}
				}

				// Cчитывается содержимое конфигурационного файла config.json,
				// а также содержимое текстовых файлов - документов, по которым будут выполняться запросы.
				vecDocs = ptrcj->GetTextDocuments();
			}
			else if (strCommand == UPDATE)
			{
				// Выполнение индексации содержимого документов.

				// Перед выполнением этой команды должен быть создан объект ConverterJSON. Проверяем существование этого объекта.
				if (!ptrcj)
				{
					std::cout << "Execute start command before." << endl;
					continue;
				}

				// Создаем объект InvertedIndex, если он еще не был создан.
				if (!ptrii)
				{
					ptrii = new InvertedIndex();

					if(!ptrii)
					{
						// Отрабатываем ситуацию, если память под объект не выделилась.
						// Выбрасываем исключение.
						throw std::bad_alloc();
					}
				}
			
				ptrii->UpdateDocumentBase(vecDocs);
			}
			else if (strCommand == SEARCH)
			{
				// Выполнение поисковых запросов. 
				// Полученные ответы на запросы записываются в json - файл ответов.
				
				// Перед выполнением этой команды должны быть созданы объекты ConverterJSON и InvertedIndex. Проверяем существование этих объектов.

				// Проверяем существование объекта ConverterJSON.
				if (!ptrcj)
				{
					std::cout << "Execute start command before." << endl;
					continue;
				}

				// Проверяем существование объекта InvertedIndex.
				if (!ptrii)
				{
					std::cout << "Execute update command before." << endl;
					continue;
				}

				// Создаем объект SearchServer, если он еще не был создан.
				if (!ptrss)
				{
					ptrss = new SearchServer(*ptrii, ptrcj->GetResponsesLimit());

					if(!ptrss)
					{
						// Отрабатываем ситуацию, если память под объект не выделилась.
						// Выбрасываем исключение.
						//throw std::bad_alloc(strOut.c_str());
						throw std::bad_alloc();
					}
				}

				// Получаем отсортированный список релевантных ответов для заданных поисковых запросов.
				// Записываем его в json-файл ответов.
				ptrcj->putAnswers(changeRItoPair(ptrss->search(ptrcj->GetRequests())));
			}
			else if (strCommand == EXIT)
			{
				// Окончание работы приложения.
				break;
			}
			else
			{
				// Введена неизвестная команда.
				cout << "Unknown command." << endl;
			}
		}
		
		// Перехватчики исключений разных типов.

		catch (const std::invalid_argument& exIA)
		{
			cerr << "Caught: " << exIA.what() << endl;
			cerr << "Type: " << typeid(exIA).name() << endl;
			// При чтении ошибочных данных из json-файлов выполнение продолжается,
			// поскольку пользователь может внести в них поправки, не прерывая работу приложения.
			continue;
		}
		catch (const std::bad_alloc& exBA)
		{
			cerr << "Caught: " << exBA.what() << endl;
			cerr << "Type: " << typeid(exBA).name() << endl;
			// При ошибках выделения памяти под объекты приложения завершаем работу.
			break;
		}
		catch (const std::runtime_error& exRT)
		{
			cerr << "Caught: " << exRT.what() << endl;
			cerr << "Type: " << typeid(exRT).name() << endl;
			// При ошибках выполнения приложения завершаем работу.
			break;
		}

		catch (...)
		{
			cerr << "I do not know what exeption, but exactly exeption." << endl;
			// При непонятном исключении также завершаем работу.
			break;
		}
	}

	// Удаляем объекты классов приложения, если они еще не были удалены-освобождаем память из под них.
	DEL(ptrcj);
	DEL(ptrii);
	DEL(ptrss);

	system("pause"); // Чтобы консолька слишком быстро не закрывалась.
	return EXIT_SUCCESS;
#endif
}
