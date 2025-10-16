#ifndef BODY_COMPONENT_H
#define BODY_COMPONENT_H

#include <CryEntitySystem/IEntityComponent.h>

class user_code_body_wrapper {
public:
	user_code_body_wrapper() = default;

	template <typename object_t>
	user_code_body_wrapper(object_t&& object)
		:	pimpl_{ std::make_unique<user_code_model<object_t>>(std::forward<object_t>(object)) }
	{}

	template <typename object_t>
	user_code_body_wrapper& operator=(object_t&& object)
	{
		pimpl_ = std::make_unique<user_code_model<object_t>>(std::forward<object_t>(object));
		return *this;
	}

	template <typename user_code_t>
	const user_code_t& user_code() const
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		return *(static_cast<const user_code_t*>(pimpl_->user_code()));
	}

	void initialize(IEntity** entity)
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->initialize(entity);
	}

	void on_shutdown()
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->on_shutdown();
	}

	void subscribe_to_game_events()
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->subscribe_to_game_events();
	}

	void unsubscribe_to_game_events()
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->unsubscribe_to_game_events();
	}

private:
	struct user_code_concept {
		virtual ~user_code_concept() = default;

		virtual const void* user_code() const = 0;
		virtual void initialize(IEntity**) = 0;
		virtual void on_shutdown() = 0;
		virtual void subscribe_to_game_events() = 0;
		virtual void unsubscribe_to_game_events() = 0;
	};

	template <typename user_code_t>
	struct user_code_model final : user_code_concept {
		template <typename object_t>
		user_code_model(object_t&& object) : object_{ std::forward<object_t>(object) } {}

		const void* user_code() const override
		{
			return &object_;
		}

		void initialize(IEntity** entity) override
		{
			object_.initialize(entity);
		}

		void on_shutdown() override
		{
			object_.on_shutdown();
		}

		void subscribe_to_game_events() override
		{
			object_.subscribe_to_game_events();
		}

		void unsubscribe_to_game_events() override
		{
			object_.unsubscribe_to_game_events();
		}

		std::remove_reference_t<user_code_t> object_;
	};

	std::unique_ptr<user_code_concept> pimpl_{};
};

namespace components {
	class body final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<body>& desc);

		template <typename user_code_t>
		const user_code_t& user_code() const
		{
			return user_code_.user_code<user_code_t>();
		}

		template <typename data_t, typename user_code_t>
		auto reset_with(user_code_t&& user_code)
		{
			user_code_ = std::forward<user_code_t>(user_code);
			user_code_.initialize(&m_pEntity);
			user_code_.subscribe_to_game_events();
		}

		auto release_body()
		{
			user_code_.on_shutdown();
			user_code_.unsubscribe_to_game_events();
		}

	private:
#ifndef RELEASE
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
#endif // !RELEASE

		user_code_body_wrapper user_code_{};
	};
}	// namespace components
#endif // !BODY_COMPONENT_H