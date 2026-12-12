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
MetaVerbStructured_X8<ID_SIZE>::MetaVerbStructured_X8(Definition const* d) noexcept
   : MetaVerbStructured_X8 {dynamic_cast<DefinitionVerb const*>(d)} {}

template<unsigned ID_SIZE>
MetaVerbStructured_X8<ID_SIZE>::MetaVerbStructured_X8(DefinitionVerb const* d) noexcept
   : Base {d ? d->mID : 0} {
   if (d)
      reversible = (d->mNameOfReverse != "");
}

template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::operator = (DefinitionVerb const* d)
noexcept -> MetaVerbStructured_X8& {
   Base::operator = (d ? d->mID : 0);

   if (d)
      reversible = (d->mNameOfReverse != "");
   return *this;
}

template<unsigned ID_SIZE>
MetaVerbStructured_X8<ID_SIZE>::operator Definition const* () const noexcept {
   return static_cast<Definition const*>(GetDefinition());
}

/// Get the verb definition                                                   
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetDefinition() const noexcept -> DefinitionVerb const* {
   return Registry::GetMetaVerbByID(*this);
}

/// Get the C++ name of the verb                                              
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetCppName() const noexcept -> Token {
   return GetDefinition()->mCppNameOf;
}

/// Get any reflected information about the verb                              
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetInfo() const noexcept -> Token {
   return GetDefinition()->mInfoOf;
}

/// Get the verb's hash                                                       
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetHash() const noexcept -> Hash {
   return GetDefinition()->mHash;
}

/// Get major verb version                                                    
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetVersionMajor() const noexcept -> unsigned {
   return GetDefinition()->mVersionMajor;
}

/// Get minor verb version                                                    
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetVersionMinor() const noexcept -> unsigned {
   return GetDefinition()->mVersionMinor;
}

/// Get the positive verb token                                               
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPositiveName() const noexcept -> Token {
   return GetDefinition()->mNameOf;
}

/// Get the negative verb token, a.k.a. the antonym                           
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetNegativeName() const noexcept -> Token {
   return GetDefinition()->mNameOfReverse;
}

/// Get the positive reflected operator token                                 
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPositiveOperator() const noexcept -> Token {
   return GetDefinition()->mOperator;
}

/// Get the negative reflected operator token                                 
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetNegativeOperator() const noexcept -> Token {
   return GetDefinition()->mOperatorReverse;
}

/// Get the default reflected precedence for the verb                         
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetPrecedence() const noexcept -> float {
   return GetDefinition()->mPrecedence;
}

/// Get the list of data types capable of this verb                           
template<unsigned ID_SIZE>
auto MetaVerbStructured_X8<ID_SIZE>::GetAble() const noexcept -> AbleList const& {
   return GetDefinition()->mAble;
}

#if LANGULUS(SAFE)
template<unsigned ID_SIZE>
MetaVerbStructured_X8<ID_SIZE>::operator bool() const noexcept {
   if (Base::operator bool()) {
      LglsAssert(GetDefinition(), "Valid meta with invalid definition");
      return true;
   }
   return false;
}
#endif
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

namespace Langulus::PORI::Inner
{
   template struct LANGULUS_EXPORT() MetaVerbStructured_X8<1>;
}
