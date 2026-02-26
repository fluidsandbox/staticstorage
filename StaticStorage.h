// SPDX-FileCopyrightText: Copyright 2025 Diego Park
// SPDX-License-Identifier: MIT
//
// MIT License
//
// Copyright (c) 2025 Diego Park
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the " Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice (including the next
// paragraph) shall be included in all copies or substantial portions of the
// Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
// ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.

#pragma once

#include "Platform.h"

// Explicit control over the lifetime of (static) objects.
//
// Use in Sandbox: given a number of singletons, but we want them initialised
// in a particular order, without allocating extra dynamic memory.
template <typename StorageType>
class sbStaticStorage
{
public:
	template <typename... Args>
	void Create(Args... args)
	{
		new (m_buffer) StorageType(args...);
	}

	void Destroy()
	{
		Storage()->~StorageType();
	}

	StorageType* Storage()
	{
		return reinterpret_cast<StorageType*>(m_buffer);
	}

private:
	alignas(alignof(StorageType)) char m_buffer[sizeof(StorageType)];
};
