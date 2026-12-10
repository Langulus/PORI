///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/HashOf.hpp>
#include <Langulus/NameOf.hpp>
#include <Langulus/CT/Info.hpp>
#include <Langulus/CT/Versioned.hpp>
#include "PORI/Export.hpp"

#define LANGULUS_META_VERBOSITY_MASTER_SWITCH() 0

namespace Langulus::PORI
{
   using RTTI::Lowercase;

   class DefinitionConst;
   class DefinitionData;
   class DefinitionTag;
   class DefinitionVerb;
   class Registry;
   
   struct MetaConst;
   struct MetaData;
   struct MetaTag;
   struct MetaVerb;
}

namespace Langulus
{
   using CMeta = PORI::MetaConst;
   using DMeta = PORI::MetaData;
   using TMeta = PORI::MetaTag;
   using VMeta = PORI::MetaVerb;
}

namespace Langulus::PORI::Inner
{
   struct MetaDataNaked;
   template<unsigned, unsigned>
   struct MetaDataStructured_XY;

   struct MetaTagNaked;
   struct MetaTagPacked_16;

   struct MetaConstNaked;
   struct MetaConstPacked_16;

   struct MetaVerbNaked;
   template<unsigned>
   struct MetaVerbStructured_X8;

   /// Convert a token to a lowercase string in the most portable way possible
   ///   @attention assumes token is ASCII                                    
   ///   @param token the token to lowercase                                  
   ///   @return the lowercase string                                         
   constexpr Lowercase ToLowercase(Token const& token) assumptious {
      LglsAssumeDev(IsASCII(token), "Token must be ASCII");
      Lowercase lc {token};
      for (char& c : lc)
         c = Langulus::ToLowercase(c);
      return lc;
   }
      
   /// Get the last, most relevant part of a token that may or may not have   
   /// namespaces in it. Essentially finds last "::" that isn't enclosed in   
   /// a template <>, and skip forward to that                                
   ///   @param token the token to scan                                       
   ///   @return the last token                                               
   constexpr Token ToLastToken(Token const& token) noexcept {
      size_t depth = 0;
      for (size_t i = token.size() - 1; i < token.size(); --i) {
         switch (token[i]) {
         case ':':
            // If no depth, then we found it                            
            if (not depth)
               return token.substr(i + 1, token.size() - i - 1);
            break;
         case '>':
            // Open template scope                                      
            ++depth;
            break;
         case '<':
            // Close template scope                                     
            if (depth)
               --depth;
            break;
         default:
            break;
         }
      }
      return token;
   }

   ///                                                                        
   ///   Abstract definition                                                  
   ///                                                                        
   /// Can be downcasted to DefinitionData, DefinitionDataPtr, DefinitionVerb,
   /// DefinitionTag, or DefinitionConst.                                     
   class Definition {
   protected:
      friend class PORI::Registry;
      template<class T>
      friend struct MetaNaked;

      // Each reflected type has a unique hash based on mCppNameOf      
      const Hash mHash;

      // @attention we can't afford strings to be pointers to static    
      //    data to avoid data behind them getting unloaded on a shared 
      //    object unload                                               
      // Original name of the type as it appears in C++                 
      const ::std::string mCppNameOf;
      // Sanitized mToken with proper capitalization, used in scripts   
      ::std::string mNameOf;
      // Each reflection may or may not have some info                  
      ::std::string mInfoOf;

      // Major version                                                  
      unsigned mVersionMajor;
      // Minor version                                                  
      unsigned mVersionMinor;

      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         // Precomputed lowercase nameof                                
         Lowercase mNameOfLowercased;

         // A sequential identifier provided by the registry            
         // Used for packing type ids                                   
         size_t mID IF_SAFE(= 0);
      #endif

      /// Construct an abstract definition                                    
      ///   @param cppname the C++ name of the definition                     
      Definition(Token const& cppname)
         : mHash      {HashOf(cppname)}
         , mCppNameOf {cppname} {}

      /// Reflect some common type properties, like info and version          
      ///   @attention must always be inline, so that boundary is relative to 
      ///      current translation unit                                       
      ///   @attention call this first, so that version is checked before any 
      ///      other changes are made to the type                             
      ///   @tparam T the type to reflect                                     
      template<class T> LANGULUS(ALWAYS_INLINED)
      void ReflectCommon() {
         // Mark complete                                               
         //mIncomplete = false;

         // Reflected version                                           
         auto v = VersionOf<T>();
         mVersionMajor = v.Major;
         mVersionMinor = v.Minor;

         // Reflected info                                              
         mInfoOf = InfoOf<T>();
      }

   public:
      // Should remain so! Only pointer to Definition is valid!         
      using CTTI_ReflectAs = void;

      Definition() = delete;
      virtual ~Definition() = default;

      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         LANGULUS_API(PORI)
         auto GetShortestUnambiguousToken() const noexcept -> ::std::string;
      #endif
   };
}
