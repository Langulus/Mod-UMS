///                                                                           
/// Langulus::Module::UMS                                                     
/// Copyright (c) 2024 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "User.hpp"
#include "UMS.hpp"


/// User construction                                                         
///   @param producer the module instance that produced the part              
///   @param descriptor instructions for configuring the part                 
User::User(UMS const* producer, Neat const& descriptor)
   : Downcastable {this}
   , ProducedFrom {producer, descriptor} {
   VERBOSE("Initializing...");
   Couple(descriptor);
   VERBOSE("Initialized");
}

/// First stage destruction
void User::Teardown() {
   ProducedFrom<UMS>::Teardown();
   Things::Part::Teardown();
}

/// Update routine                                                            
///   @param deltaTime time between updates                                   
///   @return false                                                           
bool User::Update(Time) {
   return false;
}

/// React on environmental change                                             
void User::Refresh() {
}
