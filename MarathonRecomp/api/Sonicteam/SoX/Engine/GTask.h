#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Component.h>

namespace Sonicteam::SoX::Engine
{
    class Doc;

    class GTask : public Component
    {
    public:
        struct Vftable : Component::Vftable
        {
            be<uint32_t> fpUpdate;
        };

        enum GTaskFlags : uint8_t
        {
            GTaskFlags_Update = (1 << 0)
        };

        GTaskFlags m_GTaskFlags;
        xpointer<GTask> m_pGTaskSelf;
        be<uint32_t> m_Field28;
        xpointer<GTask> m_pGTaskChild;
        xpointer<GTask> m_pGTaskParent;

        void* Destroy(uint8_t in_flags = 1)
        {
            return Component::Object::Destroy(in_flags);
        }

        void Update(double in_deltaTime = 0.0)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Component::Object::m_pVftable.get())->fpUpdate, this, in_deltaTime);
        }

        template <typename T = GTask>
        T* GetRootGTask()
        {
            auto pGTask = this;

            while (pGTask->m_pGTaskParent)
                pGTask = pGTask->m_pGTaskParent;

            return static_cast<T*>(pGTask);
        }

        template <typename T = GTask>
        T* GetParentGTask() const
        {
            return static_cast<T*>(m_pGTaskParent.get());
        }

        template <typename T = GTask>
        T* GetChildGTask() const
        {
            return static_cast<T*>(m_pGTaskChild.get());
        }

        std::string GetGTaskHierarchy() const
        {
            std::stringstream result{};
            std::vector<std::string> hierarchy{};

            auto pGTask = this;

            while (pGTask)
            {
                hierarchy.push_back(pGTask->GetName());
                pGTask = pGTask->m_pGTaskParent;
            }

            for (size_t i = hierarchy.size(); i-- > 0;)
            {
                result << hierarchy[i];

                if (i > 0)
                    result << "/";
            }

            return result.str();
        }

        bool IsRootGTask() const
        {
            return !m_pGTaskParent;
        }

        template <typename T = GTask>
        T* FindGTask(const char* in_pName)
        {
            T* result{};

            WalkGTasks([&](GTask* in_pNode) -> bool
            {
                if (strcmp(in_pNode->GetName(), in_pName) == 0)
                {
                    result = static_cast<T*>(in_pNode);
                    return false;
                }

                return true;
            });

            return result;
        }

        void WalkGTasks(const std::function<bool(GTask*)>& in_rVisitor)
        {
            auto pGTask = this;

            while (pGTask)
            {
                if (!in_rVisitor(pGTask))
                    break;
            
                pGTask = pGTask->m_pGTaskChild;
            }
        }
    };

    MARATHON_ASSERT_OFFSETOF(GTask, m_GTaskFlags, 0x20);
    MARATHON_ASSERT_OFFSETOF(GTask, m_pGTaskSelf, 0x24);
    MARATHON_ASSERT_OFFSETOF(GTask, m_Field28, 0x28);
    MARATHON_ASSERT_OFFSETOF(GTask, m_pGTaskChild, 0x2C);
    MARATHON_ASSERT_OFFSETOF(GTask, m_pGTaskParent, 0x30);
    MARATHON_ASSERT_SIZEOF(GTask, 0x34);
}
