// Реализация методов класса для работы с JSON-файлами ConverterJSON.
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <nlohmann/json.hpp>

#include "Parametres.h"
#include "Converter_json.h"

using namespace std;
using json = nlohmann::json;

// Метод для получения списка с содержимым файлов, перечисленных в config.json.
// Возвращает список с содержимым данных файлов.
std::vector<std::string> ConverterJSON::GetTextDocuments()
{
	
	// Вектор с содержимым документов (текстовых файлов), по которым будет осуществляется поиск.
	std::vector<std::string> vecDocs;
	std::fstream file; // Открываемый json-файл.

	json jsConf = json::object({}); // Информация о конфигурации приложения в виде json-объекта.
	json jsList = json::object({}); // Список документов.
	
	// Итераторы для получения содержимого json-объекта.
    json::iterator itjsConf, itjsList, itjsDoc;	
	
	std::string strOut; // Строка с сообщениями для пользователя.
	std::string strDoc; // Строка с полным названием тестового файла-документа.
	std::string strLine, strCont; // Строки для чтения содержимого тестового файла-документа.

    // Открываем файл config.json для чтения.
	file.open(confile, std::ios_base::in);
	// Проверяем открылся ли файл.
	if (!file.is_open())
	{
		// Отрабатывам ситуацию, когда файл config.json не открылся.
		// Формируем сообщение для пользователя. 
		strOut = "File " + std::string(confile);
		strOut += " is not open!";
		// Выбрасываем исключение.
		throw std::runtime_error(strOut);
	}

	// Записываем содержимое файла config.json в наш json - документ.
	file >> jsConf;

	// Закрываем файл config.json.
	file.close();

	// Считываем и проверяем содержимое файла config.json. 
	// В нем должны быть раздел config, содержащий поля name, version, max_responses,
	// а также раздел files, содержащий список текстовых файлов-документов, по которым будет осуществляться поиск.
	
	// Смотрим содержимое раздела config.
	itjsList = jsConf.find("config");
	if (itjsList == jsConf.end())
	{
		// Отрабатываем ситуацию, когда блок config в конфигурационном файле не найден.
		// Формируем сообщение для пользователя. 
		strOut = "File " + std::string(confile);
		strOut += " is invalid!";
		// Выбрасываем исключение.
		throw std::runtime_error(strOut);		
	}
	
	// Проверяем и выводим данные, считанные из блока config в config.json.
	// Проверяем наличие полей name, version, max_responses.
	if (!(itjsList->count("name")  && itjsList->count("version") && itjsList->count("max_responses")))
	{
		// Отрабатываем ситуацию, когда какие-либо поля в разделе config в конфигурационном файле отсутствуют.
		// Формируем сообщение для пользователя. 
		strOut = "Configuration data are invalid in " + std::string(confile);
		// Выбрасываем исключение.
		throw std::runtime_error(strOut);			
	}
		
	// Выводим содержимое раздела config из config.json.
	std::cout << jsConf["config"].dump(3) << endl;

	// Выполняем проверку версии приложения. Версия конфигурационного файла должна совпадать с версией приложения.
	if ( (*itjsList)["version"] != APP_VERSION)
	{
		// Отрабатываем ситуацию, когда версия конфигурационного файла не совпадает с версией приложения.
		// Формируем сообщение для пользователя. 
		strOut = "The configuration file version is not compatible.";
		// Выбрасываем исключение.
		throw std::runtime_error(strOut);			
	}
	
	// Выявляем максимальное число ответов на поисковый запрос.
	// В случае получения некорректного или отсутствующего значения, устанавливаем значение по умолчанию.
	if ((*itjsList)["max_responses"].is_number_integer())
	{
		iMax_responses = (*itjsList)["max_responses"].get<int>();
	}
	else
	{
		// Устанавливаем значение max_responses по умолчанию.
		iMax_responses = MAX_RESPONSES;
		strOut = "The default value of max_responses was been assigned." + std::to_string((long long)iMax_responses);
		std::cout << strOut << endl;
	}

	// Смотрим содержимое раздела files.
	itjsList = jsConf.find("files");
	if (itjsList == jsConf.end())
	{
		// Отрабатываем ситуацию, когда блок files в конфигурационном файле не найден.
		// Формируем сообщение для пользователя. 
		strOut = "List of documents is missing in " + std::string(confile);
		// Выбрасываем исключение.
		throw std::invalid_argument(strOut);		
	}
	
	// Перебираем список документов в разделе files и записываем содержимое текстовых файлов в вектор vecDocs.
	for (itjsDoc = itjsList->begin(); itjsDoc != itjsList->end(); itjsDoc++)
    { 
		strDoc = *itjsDoc;
		// Открываем файл с названием strDoc для чтения.
		//file.open(strDoc, std::ios_base::binary|std::ios_base::in);
		file.open(strDoc, std::ios_base::in);
		// Проверяем открылся ли файл.
		if (!file.is_open())
		{
			// Отрабатывам ситуацию, когда файл с названием strDoc не открылся.
			// Формируем сообщение для пользователя. 
			strOut = "File " + strDoc;
			strOut += " is not open.";
			// Выводим сообщение для пользователя, но работа не прерывается, переходим к следующему документу в списке.
			std::cout << strOut << endl;
		}
		else
		{
			// Записываем содержимое файла с названием strDoc в строку.
			/*
			std::streamsize size = file.tellg(); // Определяем размер текстового файла.
			std::string strCont(size, 0); // Создаем строку для чтения всего содержимого файла.
			file.seekg(0, std::ios::beg); // Ставим указатель в начало файла.
			file.read(static_cast<const char*>(strCont.c_str()), size);  // Считываем содержимое файла в строку.
			*/

			// Обнуляем строки  для чтения текстового файла-документа.
			strLine = "";
			strCont = "";

			// Ставим курсор в начало файла.
			file.seekg(std::ios::beg);
			
			// Построчно считываем содержимое текстового файла-документа до тех пор, пока не достигнем конца файла.
			while (std::getline(file, strLine))
			{
				strCont += strLine; // Добавляем считанный фрагмент файла в строку.
				strCont += " "; // Добавляем пробел в качестве разделителя между словами.
			}

			// Закрываем файл с названием strDoc.
			file.close();

			// Проверяем длину строки, полученной из содержимого текстового файла-документа.
			// Если файл пустой, выводим сообщение пользователю и переходим к следующему документу,
			// а если есть содержимое, добавляем его в вектор vecDocs.
			if (strCont.length())
			{
				// На всякий случай добавляем нуль-терминатор строки.
				// strCont += '\0';

				// Добавляем строку с содержимым документа в вектор vecDocs. 
				vecDocs.push_back(strCont);
			}
			else
			{
				// Формируем и выводим сообщение для пользователя. 
				// Пустые файлы не добавляем в vecDocs.
				strOut = "File " + strDoc;
				strOut += " is empty.";
				std::cout << strOut << endl;
			}
		}
	}
	
	// Возвращаем вектор с содержимым документов.
	return vecDocs;
}

// Метод для считывания поля max_responses для определения предельного количества ответов на один запрос.
int ConverterJSON::GetResponsesLimit()
{
	return iMax_responses;
}

// Метод для получения запросов из файла requests.json.
// Возвращает список запросов из файла requests.json.
std::vector<std::string> ConverterJSON::GetRequests()
{
	 // Вектор с содержимым поисковых запросов.
	std::vector<std::string> vecReqs;
	int iSize = 0; // Размер вектора с запросами.

	std::fstream file; // Открываемый json-файл с запросами.
	
	json jsAllReqs = json::object({}); // Список запросов в виде json-объекта.
	// Итераторы для получения содержимого json-объекта.
    json::iterator itjsReqs, itjsReqList, itjsReq;
	
	std::string strOut; // Строка с сообщениями для пользователя.
	std::string strReq; // Строка с содержимым поискового запроса.

    // Открываем файл requests.json для чтения.
	file.open(reqfile, std::ios_base::in);
	// Проверяем открылся ли файл.
	if (!file.is_open())
	{
		// Отрабатывам ситуацию, когда файл config.json не открылся.
		// Формируем сообщение для пользователя. 
		strOut = "File " + std::string(reqfile);
		strOut += " is not open!";
		// Выбрасываем исключение.
		throw std::invalid_argument(strOut);
	}

	// Записываем содержимое файла requests.json в наш json - документ.
	file >> jsAllReqs;

	// Закрываем файл requests.json.
	file.close();

	// Считываем и проверяем содержимое файла requests.json. 
	// В нем должно быть поле requests, содержащее список поисковых запросов.
	
	// Смотрим содержимое раздела requests.
	itjsReqList = jsAllReqs.find("requests");
	if (itjsReqList == jsAllReqs.end())
	{
		// Отрабатываем ситуацию, когда поле requests в файле с запросами не найдено.
		// Формируем сообщение для пользователя. 
		strOut = "List of requests is missing in " + std::string(reqfile);
		// Выбрасываем исключение.
		throw std::invalid_argument(strOut);		
	}
	
	// Перебираем список запросов в разделе requests и записываем содержимое в вектор vecReq.
	for (itjsReq = (*itjsReqList).begin(); itjsReq != (*itjsReqList).end(); itjsReq++)
    { 
		strReq = *itjsReq;
		// Добавляем строку с содержимым запроса в вектор vecReqs, если она не пустая.
		if (strReq.length())
		{
			vecReqs.push_back(*itjsReq);
		}
	}

	// Проверяем размер полученного вектора запросов. Если он пустой или наоборот, 
	// в нём больше MAX_NUM_REQUESTS запросов, выводим сообщение пользователю.
	iSize = vecReqs.size();

	if (iSize > MAX_NUM_REQUESTS)
	{
		// Выводим сообщение для пользователя о том, что число поисковых запросов больше предельно допустимого.
		// Формируем сообщение для пользователя. 
		strOut = "The number of search queries exceeds the permissible limit ";
		strOut += std::to_string((long long)MAX_NUM_REQUESTS);
		std::cout << strOut << endl;
	}
	else if (!iSize)
	{
		// Выводим сообщение для пользователя о том, что поисковые запросы отсутствуют в файле requests.json.
		// Формируем сообщение для пользователя. 
		strOut = "Search queries are missing in " + std::string(reqfile);
		std::cout << strOut << endl;
	}
	else
	{
		// Выводим сообщение для пользователя о том, что поисковые запросы считаны.
		// Формируем сообщение для пользователя. 
		strOut = "Search queries nave been loaded from ";
		strOut += reqfile;
		std::cout << strOut << endl;
	}

	// Возвращаем вектор с содержимым документов.
	return vecReqs;
}

// Метод, записывающий результаты выполнения поисковых запросов в файл answers.json.
void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int,float>>> answers)
{
	std::fstream file; // Открываемый json-файл, который будут записываться ответы на запросы.
	std::string strOut; // Строка с сообщениями для пользователя.
	std::string reqstrId; // Строка для формирования названий полей в файле answers.json.
	int iSize = answers.size(); // Размер вектора с ответами на запросы.
	int iRelevanceSize = 0; // Размер вектора со списком релевантных документов (пар docid-rank) для конкретного запроса.
	int iOs = 0; // Количество нулей, которые нужно добавить к текстовому идентификатору запроса.

	// json - объекты:
	json jsRelevance = json::object({}); // Информация о релевантности конкретного документа для определенного запроса (пара docid-rank).
	std::vector<json> jsListRelevance; // Список релевантных документов для определенного запроса.

	json jsAnswer = json::object({}); // Информация об ответах для определенного запроса в виде json - документа.
	json jsListAnswers = json::object({}); // Список, содержащий информацию об ответах для всех поисковых запросов.
	json jsAll = json::object({}); // Итоговый json - документ, содержащий информацию обо всех ответах для всех поисковых запросов.

	// Перебираем вектор с ответами на запросы и записываем полученную от него информацию в json-объекты.
	for (int i = 0; i < iSize; i++)
	{
		// Определяем размер списка релевантных документов (пар docid-rank) для запроса с номером i.
		iRelevanceSize = answers[i].size();

		if (iRelevanceSize)
		{
			// Для запроса с номером i были найдены релевантные документы.
			// Формируем запись в json - документе о том, что имеются релевантные документы.
			jsAnswer["result"] = true;
			
			// Формируем список релевантных документов (пар docid-rank), подходящих запросу с номером i.
			for (int j = 0; j < iRelevanceSize; j++)
			{
				// Создаем пару docid-rank в виде json - документа.
				jsRelevance["docid"] = answers[i][j].first;
				jsRelevance["rank"] = answers[i][j].second;

				// Добавляем пару docid-rank в json - список релевантных документов.
				jsListRelevance.push_back(jsRelevance);
			}

			// Добавляем в json - объект список релевантных документов, соответствующий данному запросу.
			jsAnswer["relevance"] = jsListRelevance;

			// Очищаем вспомогательный json - объект для записи списка релевантных документов для следующего запроса.
			jsListRelevance.clear();
		}
		else
		{
			// Для запроса с номером i подходящие документы не найдены.			
			// Формируем запись для json - документа о том, что релевантных документов нет.
			// Список релевантных документов (пар docid-rank) не добавляем, поскольку он отсутствует.
			jsAnswer["result"] = false;
		}

		// Формируем текстовый идентификатор запроса с номером i.
		// Предполагается, что число i не превышает MAX_NUM_REQUESTS.
		reqstrId = std::to_string((long long)i);

		// Вычисляем сколько нулей нужно добавить к идентификатору запроса с номером i.
		iOs = std::to_string((long long)MAX_NUM_REQUESTS).length() - reqstrId.length() - 1;

		// Добавляем нули к текстовому идентификатору запроса.
		while (iOs)
		{
			reqstrId = "0" + reqstrId;
			iOs--;
		}

		reqstrId = "request" + reqstrId;

		// Добавляем информацию с ответами на запрос с номером i в список, содержащий информацию об ответах для всех поисковых запросов.
		jsListAnswers[reqstrId] = jsAnswer;

		// Очищаем вспомогательный json - объект для записи информации об ответах для следующего запроса.
		jsAnswer.clear();
	}

	// Формируем итоговый json-документ и записываем его в файл answers.json.
	jsAll["answers"] = jsListAnswers;

	// Открываем файл answers.json для записи ответов на запросы.
	// Если этот файл не существует, создаем его заново.
	file.open(ansfile, std::ios_base::out | std::ios_base::trunc);
	// Проверяем открылся ли файл.
	if (!file.is_open())
	{
		// Отрабатываем ситуацию, когда файл answers.json не открылся.
		// Формируем сообщение для пользователя. 
		strOut = "File " + std::string(confile);
		strOut += " is not open!";
		// Выбрасываем исключение.
		throw std::runtime_error(strOut);
	}

	// Записываем json - документ в файл
	file << jsAll;

	// Закрываем файл.
	file.close();

	std::cout << "The answers are written to " << ansfile << endl;
}
