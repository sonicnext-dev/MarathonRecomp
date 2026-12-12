#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/Object.h>

#include <functional>
#include <sstream>
#include <string>

namespace Sonicteam::SoX
{
    class Component : public Object
    {
    public:
        xpointer<Component> m_pParentComponent;
        LinkNode<Component> m_SiblingComponents;
        LinkedList<Component> m_ChildComponents;

        template <typename T = Component>
        T* GetRootComponent()
        {
            auto pComponent = this;

            while (pComponent->m_pParentComponent)
                pComponent = pComponent->m_pParentComponent;

            return static_cast<T*>(pComponent);
        }

        template <typename T = Component>
        T* GetParentComponent()
        {
            return static_cast<T*>(m_pParentComponent.get());
        }

        std::string GetComponentHierarchy() const
        {
            std::stringstream result{};
            std::vector<std::string> hierarchy{};

            auto pComponent = this;

            while (pComponent)
            {
                hierarchy.push_back(pComponent->GetName());
                pComponent = pComponent->m_pParentComponent;
            }

            for (size_t i = hierarchy.size(); i-- > 0;)
            {
                result << hierarchy[i];

                if (i > 0)
                    result << "/";
            }

            return result.str();
        }

        bool IsRootComponent() const
        {
            return !m_pParentComponent;
        }

        template <typename T = Component>
        T* FindComponent(const char* in_pName)
        {
            T* result{};

            WalkComponents([&](Component* in_pNode) -> bool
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

        void WalkComponents(const std::function<bool(Component*)>& in_rVisitor, bool in_walkChildren = true)
        {
            if (const auto pParent = m_pParentComponent)
            {
                // Iterate siblings from parent.
                for (auto& rSibling : pParent->m_ChildComponents)
                {
                    if (!in_rVisitor(&rSibling))
                        break;

                    if (in_walkChildren)
                    {
                        for (auto& rChild : m_ChildComponents)
                        {
                            rChild.WalkComponents(in_rVisitor);
                            break;
                        }
                    }
                }
            }
            else
            {
                if (!in_rVisitor(this))
                    return;

                if (in_walkChildren)
                {
                    for (auto& rChild : m_ChildComponents)
                    {
                        rChild.WalkComponents(in_rVisitor);
                        break;
                    }
                }
            }
        }
    };

    MARATHON_ASSERT_OFFSETOF(Component, m_pParentComponent, 0x04);
    MARATHON_ASSERT_OFFSETOF(Component, m_SiblingComponents, 0x08);
    MARATHON_ASSERT_OFFSETOF(Component, m_ChildComponents, 0x14);
    MARATHON_ASSERT_SIZEOF(Component, 0x20);
}
