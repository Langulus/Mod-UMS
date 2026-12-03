///                                                                           
/// Langulus::Module::UMS                                                     
/// Copyright (c) 2024 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/CppAPI/User.hpp>                          
#include <Langulus/Testing.hpp>                          
#include <Langulus/Allocator.hpp>

using namespace Langulus;
using Things::Thing;


SCENARIO("Main testing scenario for UMS") {
   static MemoryState memoryState;
   
   GIVEN("Init and shutdown cycles") {
      for (int repeat = 0; repeat != 10; ++repeat) {
         // Create root entity                                          
         auto root = Thing::Root<false>("UMS");

         WHEN("Components created via abstractions (not mandatory)") {
            auto part = root.CreatePart<Things::User>();

            // Update once                                              
            root.Update({});
            root.DumpHierarchy();

            REQUIRE(part.GetCount() == 1);
            REQUIRE(part.CastsTo<Things::User>(1));
            REQUIRE(part.IsSparse());

            REQUIRE(root.GetParts().GetCount() == 1);
         }

         WHEN("Components created via tokens (mandatory)") {
         #if LANGULUS(SAFE)
            REQUIRE_THROWS(root.CreatePartToken("Missing::User"));
         #endif
            REQUIRE(Recipe::Of("Things::User").GetTarget() == MetaDataOf<Things::User>());
            auto part = root.CreatePartToken("Things::User");

            // Update once                                              
            root.Update({});
            root.DumpHierarchy();

            REQUIRE(part.GetCount() == 1);
            REQUIRE(part.CastsTo<Things::User>(1));
            REQUIRE(part.IsSparse());

            REQUIRE(root.GetParts().GetCount() == 1);
         }

      }
      REQUIRE(memoryState.Assert());
      REQUIRE_FALSE(Allocator::CollectGarbage());
   }
}