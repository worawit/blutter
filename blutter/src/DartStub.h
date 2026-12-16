#pragma once
#include <string>
#include "DartFnBase.h"
#include <vm/stub_code_list.h>

// forward declaration
class DartAbstractType;

class DartStub : public DartFnBase
{
public:
	enum Kind : int32_t {
#ifndef DART_UNIFIED_STUB_CODE_LIST
#define DO(member, name) name ## Stub,
		OBJECT_STORE_STUB_CODE_LIST(DO)
#undef DO
#endif
		BuildNonGenericMethodExtractorStub,
		BuildGenericMethodExtractorStub,
#define DO(name) name ## VMStub,
		VM_STUB_CODE_LIST(DO)
#undef DO
#ifdef DART_UNIFIED_STUB_CODE_LIST
		// Older Dart versions had these as separate object-store stubs. They
		// are now all part of VM_STUB_CODE_LIST; keep the old names as aliases
		// for code analysis.
		InitAsyncStub = InitAsyncVMStub,
		DefaultTypeTestStub = DefaultTypeTestVMStub,
		DefaultNullableTypeTestStub = DefaultNullableTypeTestVMStub,
		AllocateMintSharedWithFPURegsStub = AllocateMintSharedWithFPURegsVMStub,
		AllocateMintSharedWithoutFPURegsStub = AllocateMintSharedWithoutFPURegsVMStub,
		InitLateStaticFieldStub = InitLateStaticFieldVMStub,
		InitLateFinalStaticFieldStub = InitLateFinalStaticFieldVMStub,
		LateInitializationErrorSharedWithFPURegsStub = LateInitializationErrorSharedWithFPURegsVMStub,
		LateInitializationErrorSharedWithoutFPURegsStub = LateInitializationErrorSharedWithoutFPURegsVMStub,
		WriteBarrierWrappersStub = WriteBarrierWrappersVMStub,
		ArrayWriteBarrierStub = ArrayWriteBarrierVMStub,
#endif
		SharedStub,
		AllocateUserObjectStub,
		TypeCheckStub,
		UnknownStub,
	};

	DartStub(const dart::CodePtr ptr, Kind kind, uint64_t addr, int64_t size, std::string name) :
		DartFnBase(addr, size, std::move(name)), ptr(ptr), kind(kind) {}
	DartStub() = delete;
	DartStub(const DartStub&) = default;
	DartStub(DartStub&&) = delete;
	DartStub& operator=(const DartStub&) = delete;
	virtual ~DartStub() {}

	virtual std::string FullName() const { return name + "Stub"; }
	virtual bool IsStub() const { return true; }

	// some stub might contain multiple of duplicated stubs
	// this functionality is needed only for DartStub (no subclasses)
	DartStub* Split(uint64_t another_ep_addr) {
		const auto updateSize = another_ep_addr - ep_addr;
		auto newStub = new DartStub(ptr, kind, another_ep_addr, size - updateSize, name);
		size = updateSize;
		return newStub;
	}

	const dart::CodePtr ptr;
	const Kind kind;
};

// only for non-predefined class
// these stubs just call AllocateObjectStub with their types
//   and call AllocateObjectParameterizedStub if there is a type parameter
class DartAllocateStub : public DartStub {
public:
	DartAllocateStub(const dart::CodePtr ptr, uint64_t addr, int64_t size, uint32_t cid, std::string name) :
		DartStub(ptr, AllocateUserObjectStub, addr, size, std::move(name)), cid(cid) {}
	DartAllocateStub() = delete;
	DartAllocateStub(const DartAllocateStub&) = delete;
	DartAllocateStub(DartAllocateStub&&) = delete;
	DartAllocateStub& operator=(const DartAllocateStub&) = delete;

	//virtual std::string Name() const { return "Allocate" + name + "Stub"; }
	virtual std::string FullName() const { return "Allocate" + name + "Stub"; }
	virtual uint32_t ReturnType() const { return cid; }

private:
	const uint32_t cid; // class id
};

// TypeTestStub
class DartTypeStub : public DartStub {
public:
	DartTypeStub(const dart::CodePtr ptr, const uint64_t addr, int64_t size, const DartAbstractType& abType, std::string name) :
		DartStub(ptr, TypeCheckStub, addr, size, std::move(name)), abType(abType) {}
	DartTypeStub() = delete;
	DartTypeStub(const DartTypeStub&) = delete;
	DartTypeStub(DartTypeStub&&) = delete;
	DartTypeStub& operator=(const DartTypeStub&) = delete;

	//virtual std::string Name() const { return "IsType_" + name + "_Stub"; }
	virtual std::string FullName() const { return "IsType_" + name + "_Stub"; }

	// With the Record type in Dart 3.0, Test stub can be Type or RecordType
	// So, we have to use AbstractType
	const DartAbstractType& abType;
};

class DartNativeFn : public DartFnBase
{
public:
	DartNativeFn(uint64_t addr, int64_t size, std::string name) :
		DartFnBase(addr, size, std::move(name)) {}
	DartNativeFn() = delete;
	DartNativeFn(const DartNativeFn&) = delete;
	DartNativeFn(DartNativeFn&&) = delete;
	DartNativeFn& operator=(const DartNativeFn&) = delete;
};