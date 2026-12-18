#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Component.h>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/LinkNeighborOffsetIterator.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/SoX/RefLinkNode.h>

#include <functional>
#include <sstream>
#include <string>

namespace Sonicteam::SoX::Engine
{
    class Doc;

    class Task : public Component, public MessageReceiver
    {
    public:
        struct Vftable : Component::Vftable
        {
            be<uint32_t> fpUpdate;
        };

        enum TaskFlags : uint8_t
        {
            TaskFlags_None = (0 << 0),
            TaskFlags_Destroy = (1 << 0),
            TaskFlags_Update = (1 << 2)
        };

        TaskFlags m_TaskFlags;
        be<uint32_t> m_ElapsedTime;
        LinkNeighbor<Task> m_TaskSiblings;
        xpointer<Task> m_pTaskParent;
        xpointer<Task> m_pTaskChild;
        xpointer<Doc> m_pDoc;
        LinkedList<RefLinkNode<Task>> m_Field40;

        void* Destroy(uint8_t in_flags = 1)
        {
            return Component::Object::Destroy(in_flags);
        }

        void Update(double in_deltaTime = 0.0)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Component::Object::m_pVftable.get())->fpUpdate, this, in_deltaTime);
        }

        template <typename T = Task>
        T* GetRootTask()
        {
            auto pTask = this;

            while (pTask->m_pTaskParent)
                pTask = pTask->m_pTaskParent;

            return static_cast<T*>(pTask);
        }

        template <typename T = Task>
        T* GetTaskLayer()
        {
            auto pTask = this;

            while (pTask)
            {
                const auto pParent = pTask->m_pTaskParent.get();

                // Parent is root.
                if (pParent && pParent->IsRootTask())
                    break;

                pTask = pParent;
            }

            if (!std::string_view(pTask->GetName()).starts_with("TL_"))
                return nullptr;

            return pTask;
        }

        template <typename T = Task>
        T* GetParentTask() const
        {
            return static_cast<T*>(m_pTaskParent.get());
        }

        template <typename T = Task>
        T* GetChildTask() const
        {
            return static_cast<T*>(m_pTaskChild.get());
        }

        template <typename T = Doc>
        T* GetDoc() const
        {
            return static_cast<T*>(m_pDoc.get());
        }

        std::string GetTaskHierarchy() const
        {
            std::stringstream result{};
            std::vector<std::string> hierarchy{};

            auto pTask = this;

            while (pTask)
            {
                hierarchy.push_back(pTask->GetName());
                pTask = pTask->m_pTaskParent;
            }

            for (size_t i = hierarchy.size(); i-- > 0;)
            {
                result << hierarchy[i];

                if (i > 0)
                    result << "/";
            }

            return result.str();
        }

        bool IsRootTask() const
        {
            return !m_pTaskParent;
        }

        template <typename T = Task>
        T* FindTask(const char* in_pName)
        {
            T* result{};

            WalkTasks([&](Task* in_pNode) -> bool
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

        void WalkTasks(const std::function<bool(Task*)>& in_rVisitor, bool in_walkChildren = true)
        {
            for (auto& rTask : *this)
            {
                if (!in_rVisitor(&rTask))
                    break;

                if (in_walkChildren && rTask.m_pTaskChild)
                    rTask.m_pTaskChild->WalkTasks(in_rVisitor);
            }
        }

        using iterator = LinkNeighborOffsetIterator<Task>;
        using const_iterator = LinkNeighborOffsetIterator<Task, true>;

        iterator begin()
        {
            return iterator(this, &m_TaskSiblings);
        }

        iterator end()
        {
            return iterator(nullptr, &m_TaskSiblings);
        }

        const_iterator begin() const
        {
            return const_iterator(this, &m_TaskSiblings);
        }

        const_iterator end() const
        {
            return const_iterator(nullptr, &m_TaskSiblings);
        }
    };

    MARATHON_ASSERT_OFFSETOF(Task, m_TaskFlags, 0x24);
    MARATHON_ASSERT_OFFSETOF(Task, m_ElapsedTime, 0x28);
    MARATHON_ASSERT_OFFSETOF(Task, m_TaskSiblings, 0x2C);
    MARATHON_ASSERT_OFFSETOF(Task, m_pTaskParent, 0x34);
    MARATHON_ASSERT_OFFSETOF(Task, m_pTaskChild, 0x38);
    MARATHON_ASSERT_OFFSETOF(Task, m_pDoc, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Task, m_Field40, 0x40);
    MARATHON_ASSERT_SIZEOF(Task, 0x4C);
}
