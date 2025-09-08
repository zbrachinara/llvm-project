#include "llvm/IR/PassManager.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Type.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"

#include "llvm/Transforms/Utils/AddStoreForCallInstArg.h"

using namespace llvm;

static bool isStackStorable(Type *Ty) {
  if (!Ty) return false;
  if (!Ty->isFirstClassType()) return false;       // must be an actual value
  if (Ty->isTokenTy()) return false;               // token cannot be in memory
  if (!Ty->isSized()) return false;                // opaque/unsized types
  if (Ty->isLabelTy()) return false;               // FirstClassType also includes labels/metadata so have to filter those out
  if (Ty->isMetadataTy()) return false;
  return true;
}

PreservedAnalyses ArgStorePass::run(Function &F, FunctionAnalysisManager &) {
  if (F.isDeclaration()) return PreservedAnalyses::all();

  Instruction *AllocaInsertPt = &*F.getEntryBlock().getFirstInsertionPt();
  bool Changed = false;

  for (BasicBlock &BB : F) {
    for (Instruction &I : BB) {
      auto *CB = dyn_cast<CallBase>(&I);
      if (!CB) continue;

      if (CB->isInlineAsm()) continue;

      IRBuilder<> BeforeCall(CB);

      for (unsigned i = 0; i < CB->arg_size(); ++i) {
        Value *Arg = CB->getArgOperand(i);
        Type *Ty = Arg->getType();

        if (isStackStorable(Ty)) {
          IRBuilder<> InEntry(AllocaInsertPt);
          AllocaInst *alloc_inst = InEntry.CreateAlloca(Ty, nullptr,
            F.getName() + Twine("_call") + Twine(CB->getDebugLoc().getLine()) +
            "_arg" + Twine(i));

          BeforeCall.CreateStore(Arg, alloc_inst);

          Changed = true;
        }
      }
    }
  }

  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all(); // functions are affected so analyses might not be preserved
}

