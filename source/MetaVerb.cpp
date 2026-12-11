///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#include <Langulus/PORI/Registry.hpp>
#include <Langulus/MetaVerb.hpp>
#include "DefinitionVerb.hpp"

using namespace Langulus::PORI::Inner;


#if LANGULUS_FEATURE(MANAGED_REFLECTION)
template<unsigned ID_SIZE>
constexpr MetaVerbStructured_X8<ID_SIZE>::MetaVerbStructured_X8(nullptr_t) noexcept
   : Base {0} {}

template<unsigned ID_SIZE>
constexpr MetaVerbStructured_X8<ID_SIZE>::MetaVerbStructured_X8(Inner::Definition const* d) noexcept
   : MetaVerbStructured_X8 {dynamic_cast<DefinitionVerb const*>(d)} {}

template<unsigned ID_SIZE>
constexpr MetaVerbStructured_X8<ID_SIZE>::MetaVerbStructured_X8(DefinitionVerb const* d) noexcept
   : Base {d ? d->mID : 0} {
   if (d)
      reversible = (d->mNameOfReverse != "");
}

template<unsigned ID_SIZE>
constexpr auto MetaVerbStructured_X8<ID_SIZE>::operator = (nullptr_t)
noexcept -> MetaVerbStructured_X8& {
   Base::operator = (0);
   return *this;
}

template<unsigned ID_SIZE>
constexpr auto MetaVerbStructured_X8<ID_SIZE>::operator = (DefinitionVerb const* d)
noexcept -> MetaVerbStructured_X8& {
   Base::operator = (d ? d->mID : 0);

   if (d)
      reversible = (d->mNameOfReverse != "");
   return *this;
}

template<unsigned ID_SIZE>
constexpr bool MetaVerbStructured_X8<ID_SIZE>::operator == (const MetaVerbStructured_X8& rhs) const noexcept {
   return Base::operator == (rhs);
}

template<unsigned ID_SIZE>
constexpr MetaVerbStructured_X8<ID_SIZE>::operator Inner::Definition const* () const noexcept {
   return static_cast<Inner::Definition const*>(GetDefinition());
}

/// Get the verb definition                                                   
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetDefinition() const noexcept -> DefinitionVerb const* {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id);
   return {};
}

/// Get the C++ name of the verb                                              
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetCppName() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mCppNameOf;
   return {};
}

/// Get any reflected information about the verb                              
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetInfo() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mInfoOf;
   return {};
}

/// Get the verb's hash                                                       
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetHash() const noexcept -> Hash {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mHash;
   return {};
}

/// Get major verb version                                                    
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetVersionMajor() const noexcept -> unsigned {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mVersionMajor;
   return 0;
}

/// Get minor verb version                                                    
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetVersionMinor() const noexcept -> unsigned {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mVersionMinor;
   return 0;
}

/// Get the positive verb token                                               
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPositiveName() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mNameOf;
   return DefinitionVerb::InvalidName;
}

/// Get the negative verb token, a.k.a. the antonym                           
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetNegativeName() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mNameOfReverse;
   return DefinitionVerb::InvalidName;
}

/// Get the positive reflected operator token                                 
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPositiveOperator() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mOperator;
   return {};
}

/// Get the negative reflected operator token                                 
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetNegativeOperator() const noexcept -> Token {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mOperatorReverse;
   return {};
}

/// Get the default reflected precedence for the verb                         
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPrecedence() const noexcept -> float {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mPrecedence;
   return 0;
}

/// Get the list of data types capable of this verb                           
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetAble() const noexcept -> AbleList const& {
   const auto id = Base::GetID();
   if (id)
      return Registry::GetMetaVerbByID(id)->mAble;

   static const AbleList fallback;
   return fallback;
}

/// Check if the verb has a negative token defined                            
template<unsigned ID_SIZE>
constexpr bool MetaVerbStructured_X8<ID_SIZE>::IsReversible() const noexcept {
   return reversible;
}

#if LANGULUS(SAFE)
template<unsigned ID_SIZE>
MetaVerbStructured_X8<ID_SIZE>::operator bool() const noexcept {
   if (Base::operator bool()) {
      LglsAssert(Registry::GetMetaVerbByID(Base::GetID()),
         "Valid meta with invalid definition");
      return true;
   }
   return false;
}
#endif

template struct LANGULUS_EXPORT() MetaVerbStructured_X8<1>;

#endif

/// Get the positive verb token                                               
auto MetaVerbNaked::GetPositiveName() const noexcept -> Token {
   if (mDefinition)
      return mDefinition->mNameOf;
   return DefinitionVerb::InvalidName;
}

/// Get the negative verb token, a.k.a. the antonym                           
auto MetaVerbNaked::GetNegativeName() const noexcept -> Token {
   if (mDefinition)
      return mDefinition->mNameOfReverse;
   return DefinitionVerb::InvalidName;
}

/// Get the positive reflected operator token                                 
auto MetaVerbNaked::GetPositiveOperator() const noexcept -> Token {
   if (mDefinition)
      return mDefinition->mOperator;
   return {};
}

/// Get the negative reflected operator token                                 
auto MetaVerbNaked::GetNegativeOperator() const noexcept -> Token {
   if (mDefinition)
      return mDefinition->mOperatorReverse;
   return {};
}

/// Get the default reflected precedence for the verb                         
auto MetaVerbNaked::GetPrecedence() const noexcept -> float {
   return mDefinition ? mDefinition->mPrecedence : 0;
}

/// Get the list of data types capable of this verb                           
auto MetaVerbNaked::GetAble() const noexcept -> AbleList const& {
   if (not mDefinition) {
      static const AbleList fallback;
      return fallback;
   }

   return mDefinition->mAble;
}

/// Check if the verb has a negative token defined                            
bool MetaVerbNaked::IsReversible() const noexcept {
   if (mDefinition)
      return not mDefinition->mNameOfReverse.empty();
   return false;
}