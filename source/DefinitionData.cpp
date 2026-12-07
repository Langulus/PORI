///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#include <Langulus/PORI/Registry.hpp>
#include "DefinitionData.hpp"


namespace Langulus::PORI
{
   namespace
   {
      /// These functions are used to reduce the number of generated unique   
      /// lambdas at reflection time. All standard pointers are the same.     
      void SparseDefaultDeref(void* from, void* to) {
         auto typed_from = static_cast<void**>(from);
         auto typed_to   = static_cast<void**>(to);
         *typed_to = *typed_from;
      };

      void SparseDefaultConstructor(void* at) noexcept {
         auto atT = static_cast<void**>(at);
         new (atT) void* {};
      };

      void SparseCopyConstructor(void* from, void* to) noexcept {
         auto fromT = static_cast<void**>(from);
         auto toT = static_cast<void**>(to);
         *toT = *fromT;
      };
      
      auto SparseCompare(const void* lhs, const void* rhs) noexcept -> Compared {
         auto lhsT = static_cast<void const* const*>(lhs);
         auto rhsT = static_cast<void const* const*>(rhs);
         return *lhsT == *rhsT ? Compared::Equal : Compared::Unordered;
      };

      bool SparseCompareEqual(const void* lhs, const void* rhs) noexcept {
         auto lhsT = static_cast<void const* const*>(lhs);
         auto rhsT = static_cast<void const* const*>(rhs);
         return *lhsT == *rhsT;
      };

      auto SparseHash(void* lhs) noexcept -> Hash {
         auto lhsT = static_cast<void**>(lhs);
         return HashOf<true>(*lhsT);
      };
   }

   /// Reflect some common origin type traits                                 
   void DefinitionData::ReflectOrigin(size_t minElements, size_t sizeofT) {
      mConst      = false;
      mOrigin     = this;
      mDecvqOnce  = this;
      mDecvqAll   = this;

      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         // Origin type encountered, time to reserve a new ID           
         mID = Registry::ReserveDataID(this);
         mDedicatedID = true;
      #endif
      
      // Calculate the allocation table                                 
      for (size_t bit = 0; bit < sizeof(size_t) * 8u; ++bit) {
         size_t const threshold = size_t {1} << bit;
         size_t const elements = threshold / sizeofT;
         mAllocationTable[bit] = minElements > elements
            ? minElements : elements;
      }
   }
   
   /// Reflect some common constant origin properties                         
   void DefinitionData::ReflectConstOrigin() {
      mConst     = true;
      mSuffixOf  = mOrigin->mSuffixOf;
      mFilesOf   = mOrigin->mFilesOf;
      mDecvqOnce = mOrigin;
      mDecvqAll  = mOrigin;
      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         mID     = mDecvqOnce->mID;
      #endif
      
      auto decvq = const_cast<DefinitionData*>(mDecvqOnce);
      decvq->mAddConst = this;
      
      mConcrete = mOrigin->mConcrete;
      mProducer = mOrigin->mProducer;

      //                                                                
      // Constructor reflections                                        
      // Reuse the same lambdas as the dequalified reflection           
      mDefaultConstructor = mOrigin->mDefaultConstructor;
      mCopyConstructor = mOrigin->mCopyConstructor;
      mReferConstructor = mOrigin->mReferConstructor;
      mCloneConstructor = mOrigin->mCloneConstructor;
      mDisownConstructor = mOrigin->mDisownConstructor;
      mMoveConstructor = mOrigin->mMoveConstructor;
      mAbandonConstructor = mOrigin->mAbandonConstructor;
      mDestructor = mOrigin->mDestructor;

      //                                                                
      // Other utilities                                                
      mHasher = mOrigin->mHasher;
      mReferencer = mOrigin->mReferencer;
      mComparer = mOrigin->mComparer;
      mComparerEqual = mOrigin->mComparerEqual;
      mResolver = mOrigin->mResolver;
      mMinimalAllocation = mOrigin->mMinimalAllocation;

      #if LANGULUS_FEATURE(MANAGED_MEMORY)
         mPoolTactic       = mOrigin->mPoolTactic;
         mMinimalPoolSize  = mOrigin->mMinimalPoolSize;
      #endif

      memcpy(mAllocationTable, mOrigin->mAllocationTable, sizeof(mAllocationTable));

      mBases = mOrigin->mBases;
      mMorphismsTo = mOrigin->mMorphismsTo;
      mNamedValues = mOrigin->mNamedValues;
      mMembers = mOrigin->mMembers;
   }
   
   /// Reflect common sparse traits                                           
   void DefinitionData::ReflectStandardSparse(bool mut, bool complete, bool denserComplete, size_t minElements) {
      mPOD       = true;
      mNullable  = true;
      mAbstract  = false;

      //                                                                
      // Constructor reflections                                        
      // @note these are allowed even if T is constant                  
      mDefaultConstructor = SparseDefaultConstructor;
      mCopyConstructor    = SparseCopyConstructor;
      mReferConstructor   = SparseCopyConstructor;
      mDisownConstructor  = SparseCopyConstructor;
      mMoveConstructor    = SparseCopyConstructor;
      mAbandonConstructor = SparseCopyConstructor;

      if (complete) {
         // Always use the origin cloning routine                       
         mCloneConstructor = mOrigin->mCloneConstructor;
      }

      if (denserComplete)
         mDereference     = SparseDefaultDeref;

      //                                                                
      // Assignment reflections                                         
      // @note allowed only if T is mutable                             
      if (mut) {
         mCopyAssigner    = SparseCopyConstructor;
         mReferAssigner   = SparseCopyConstructor;
         mDisownAssigner  = SparseCopyConstructor;
         mMoveAssigner    = SparseCopyConstructor;
         mAbandonAssigner = SparseCopyConstructor;
      
         if (complete) {
            // Always use the origin cloning routine                    
            mCloneAssigner = mOrigin->mCloneAssigner;
         }
      }

      //                                                                
      // Other utilities                                                
      mHasher        = SparseHash;   
      mComparer      = SparseCompare;         
      mComparerEqual = SparseCompareEqual;         

      // Calculate the allocation table                                 
      for (size_t bit = 0; bit < sizeof(size_t) * 8u; ++bit) {
         size_t const threshold = size_t {1} << bit;
         size_t const elements = threshold / sizeof(void*);
         mAllocationTable[bit] = minElements > elements ? minElements : elements;
      }

      if (complete) {
         // Bases, verbs, and members come from origin                  
         // so that we don't have unnecessary indirections when checking
         // type properties at runtime                                  
         mBases    = mOrigin->mBases;
         mVerbs    = mOrigin->mVerbs;
         mMembers  = mOrigin->mMembers;
      }
   }

   /// Reflect common custom pointer traits                                   
   void DefinitionData::ReflectCustomSparse(bool mut, bool complete, size_t minElements, size_t sizeofT) {
      mPOD       = true;
      mNullable  = true;
      mAbstract  = false;

      //                                                                
      // Constructor reflections                                        
      if (complete) {
         // Always use the origin cloning routine                       
         mCloneConstructor = mOrigin->mCloneConstructor;
      }
      
      //                                                                
      // Assignment reflections                                         
      // @note allowed only if T is mutable                             
      if (mut) {
         if (complete) {
            // Always use the origin cloning routine                    
            mCloneAssigner = mOrigin->mCloneAssigner;
         }
      }
      
      // Calculate the allocation table                                 
      for (size_t bit = 0; bit < sizeof(size_t) * 8u; ++bit) {
         size_t const threshold = size_t {1} << bit;
         size_t const elements = threshold / sizeofT;
         mAllocationTable[bit] = minElements > elements ? minElements : elements;
      }

      if (complete) {
         // Bases, verbs, and members come from origin                  
         // so that we don't have unnecessary indirections when checking
         // type properties at runtime                                  
         mBases    = mOrigin->mBases;
         mVerbs    = mOrigin->mVerbs;
         mMembers  = mOrigin->mMembers;
      }
   }
}
