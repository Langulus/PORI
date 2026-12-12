///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/PORI/Meta.hpp>


namespace Langulus::PORI
{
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

      // Each reflected type has a hash based on mCppNameOf             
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