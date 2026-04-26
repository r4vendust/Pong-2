#pragma once

#include <raylib.h>
#include <string>
#include <unordered_map>
#include <memory>
#include <iostream>
#include <stdexcept>
#include "SpriteSheet.hpp"

template<typename T>
struct AssetLoader;

template<>
struct AssetLoader<Texture2D>
{
	static Texture2D Load(const std::string& path)
	{
		Texture2D texture = LoadTexture(path.c_str());
		if (texture.id == 0)
		{
			std::cerr << "Failed to load texture: " << path << std::endl;
		}
		return texture;
	}
	static void Unload(Texture2D& asset)
	{
		UnloadTexture(asset);
	}
};

template<>
struct AssetLoader<SpriteSheet>
{
	static SpriteSheet Load(const std::string& path, int rows, int cols)
	{
		Texture2D tex = LoadTexture(path.c_str());
		if (tex.id == 0)
		{
			std::cerr << "[Error]Failed to load texture for SpriteSheet: " << path << std::endl;
			return SpriteSheet{tex, rows, cols, 0, 0};
		}
		return SpriteSheet{
			tex,
			rows,
			cols,
			tex.width / cols,
			tex.height / rows
		};
	}
	static void Unload(SpriteSheet& asset)
	{
		UnloadTexture(asset.texture);
	}
};

template<>
struct AssetLoader<Sound> {
	static Sound Load(const std::string& path)
	{
		Sound sound = LoadSound(path.c_str());
		if (sound.frameCount == 0)
		{
			std::cerr << "[Error] Failed to load sound: " << path << std::endl;

		}
		return sound;
	}
	static void Unload(Sound& asset) {
		UnloadSound(asset);
	}

};

template<>
struct AssetLoader<Font> 
{
	static Font Load(const std::string& path)
	{
		Font font = LoadFont(path.c_str());
		if (font.texture.id == 0)
		{
			std::cerr << "[Error] Failed to load font: " << path << std::endl;
		}
		return font;
	}
	static void Unload(Font& asset) {
		UnloadFont(asset);
	}
};

class AssetManager
{
public:
	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;

	static AssetManager& Get()
	{
		static AssetManager instance;
		return instance;
	}

	// Method Template for loading assets
	template<typename T, typename...  Args>
	void Load(const std::string& name, const std::string& path, Args&&... args) {
		auto& cache = GetCache<T>();
		if (cache.find(name) == cache.end())
		{
			T asset = AssetLoader<T>::Load(path, std::forward<Args>(args)...);
			cache[name] = asset;
			std::cout << "[AssetManager] Loaded: " << name << " from" << path << std::endl;
		}
	}

	// Method Template for retrieving assets
	template<typename T>
	T& GetAsset(const std::string& name) {
		auto& cache = GetCache<T>();
		if (auto it = cache.find(name); it != cache.end()) 
		{
			return it->second;
		}
		else
		{
			throw std::runtime_error("Asset not found: " + name);
		}
	}	

	// Method Template for unloading assets
	void Unload() {
		UnloadCache<Texture2D>();
		UnloadCache<Sound>();
		UnloadCache<Font>();
		std::cout << "[AssetManager] Unloaded all assets." << std::endl;
	}
private:
	AssetManager() = default;

	template<typename T>
	std::unordered_map<std::string, T>& GetCache() {
		static std::unordered_map<std::string, T> cache;
		return cache;
	}

	template<typename T>
	void UnloadCache() {
		auto& cache = GetCache<T>();
		for (auto& [name, asset] : cache) {
			AssetLoader<T>::Unload(asset);
		}
		cache.clear();
	}
	
};