// SPDX-License-Identifier: GPL-2.0-only
// Copyright © mozahzah. All rights reserved.
// Author: mozahzah

#pragma once

#include "SynchraCommon.h"

namespace synchra
{
    template<typename T>
    class SpinWriteObject
    {
    public:
        explicit SpinWriteObject(const T& ObjectValue = T()) :
            m_ObjectStorage(std::make_unique<T>(ObjectValue)),
            m_Object(m_ObjectStorage.get())
        {
        }

        SpinWriteObject(SpinWriteObject&& Other) noexcept :
            m_ObjectStorage(std::move(Other.m_ObjectStorage)),
            m_Object(m_ObjectStorage.get())
        {
            Other.m_Object.store(nullptr);
        }

        SpinWriteObject(const SpinWriteObject&) = delete;
        SpinWriteObject& operator=(const SpinWriteObject&) = delete;

    private:
        class ScopedLock
        {
        private:
            explicit ScopedLock(SpinWriteObject<T>& SpinOnWriteObject) :
                m_SpinOnWriteObject(SpinOnWriteObject)
            {
            }
            ~ScopedLock()
            {
                m_SpinOnWriteObject.Unlock(*m_SpinOnWriteObject.m_ObjectStorage);
            }

            ScopedLock(ScopedLock&&) = delete;
            ScopedLock(const ScopedLock&) = delete;
            ScopedLock& operator=(const ScopedLock&) = delete;

        private:
            SpinWriteObject<T>& m_SpinOnWriteObject;
            friend class SpinWriteObject;
        };

    public:
        struct LockedValue
        {
            const SpinWriteObject::ScopedLock ScopedLock;
            const T& Value;
        };

    public:
        const LockedValue LockForRead()
        {
            return LockedValue{ SpinWriteObject::ScopedLock(*this), *m_Object.exchange(nullptr) };
        }

        void Write(const T& NewObject)
        {
            std::unique_ptr<const T> NewObjectStorage = std::make_unique<T>(NewObject);
            const T* Expected = m_ObjectStorage.get();
            const T* Desired = NewObjectStorage.get();
            while (!m_Object.compare_exchange_weak(Expected, Desired))
            {
                Expected = m_ObjectStorage.get();
            }
            m_ObjectStorage = std::move(NewObjectStorage);
        }

    private:
        void Unlock(const T& Object)
        {
            m_Object.store(&Object);
        }

    private:
        std::unique_ptr<const T> m_ObjectStorage;
        std::atomic<const T*> m_Object;
    };
}