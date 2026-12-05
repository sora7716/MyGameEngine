#pragma once
#include "Logger.h"
#include <cstdint>
#include <string>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <fstream>
#include <cassert>
namespace saveLoadUtility {
	/// <summary>
	/// 値の保存
	/// </summary>
	/// <typeparam name="T">型</typeparam>
	/// <param name="filePath">ファイル名</param>
	/// <param name="label">ラベル</param>
	/// <param name="value">値</param>
	/// <param name="indent">インデント</param>
	template <typename T>
	void Save(const std::string& filePath,const std::string& label,T value,int32_t indent) {
		//パスを設定
		std::filesystem::path path = filePath;

		//フォルダを作成(存在しなければ)
		std::filesystem::create_directory(path.parent_path());

		nlohmann::json jsonData;
		jsonData[label] = value;

		//Jsonファイルを開く
		std::ofstream outputFile(path);

		//ファイルが開けるか確認
		if(!outputFile.is_open()) {
			Logger::OutputLog(filePath + "が開けませんでした");
			assert(false);
			return;
		}

		//Jsonに書き込み
		outputFile << jsonData.dump(indent);
	}

	/// <summary>
	/// 読み込み
	/// </summary>
	/// <param name="filePath">ファイル名</param>
	/// <param name="label">ラベル</param>
	/// <param name="resultJsonData">書き出したJsonData</param>
	/// <returns>成功したか</returns>
	bool Load(const std::string& filePath,const std::string& label,nlohmann::json& resultJsonData);
}

