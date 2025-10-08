#pragma once

namespace Core {

	class Application
	{
	public:
		virtual ~Application() noexcept = default;

		virtual void Init() = 0;
		virtual void BindCommands() = 0;
		virtual void OnUpdate(uint32_t time) = 0;
	};

}