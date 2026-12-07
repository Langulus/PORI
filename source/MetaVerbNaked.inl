///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once


namespace Langulus::PORI::Inner
{
   /// Get the positive verb token                                            
   inline auto MetaVerbNaked::GetPositiveName() const noexcept -> Token {
      if (mDefinition)
         return mDefinition->mNameOf;
      return DefinitionVerb::InvalidName;
   }

   /// Get the negative verb token, a.k.a. the antonym                        
   inline auto MetaVerbNaked::GetNegativeName() const noexcept -> Token {
      if (mDefinition)
         return mDefinition->mNameOfReverse;
      return DefinitionVerb::InvalidName;
   }

   /// Get the positive reflected operator token                              
   inline auto MetaVerbNaked::GetPositiveOperator() const noexcept -> Token {
      if (mDefinition)
         return mDefinition->mOperator;
      return {};
   }

   /// Get the negative reflected operator token                              
   inline auto MetaVerbNaked::GetNegativeOperator() const noexcept -> Token {
      if (mDefinition)
         return mDefinition->mOperatorReverse;
      return {};
   }

   /// Get the default reflected precedence for the verb                      
   inline auto MetaVerbNaked::GetPrecedence() const noexcept -> float {
      return mDefinition ? mDefinition->mPrecedence : 0;
   }

   /// Get the list of data types capable of this verb                        
   inline auto MetaVerbNaked::GetAble() const noexcept -> DefinitionVerb::AbleList const& {
      if (not mDefinition) {
         static const DefinitionVerb::AbleList fallback;
         return fallback;
      }

      return mDefinition->mAble;
   }

   /// Check if the verb has a negative token defined                         
   constexpr bool MetaVerbNaked::IsReversible() const noexcept {
      if (mDefinition)
         return not mDefinition->mNameOfReverse.empty();
      return false;
   }
}
