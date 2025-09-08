#include "llvm/IR/PassManager.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/Support/raw_ostream.h"

#include "llvm/Transforms/Utils/SplitBlocksOnCallInst.h"

using namespace llvm;

PreservedAnalyses SplitBlockOnCallPass::run(Function &F, FunctionAnalysisManager &) {
    bool Changed = false;

    SmallVector<CallInst*, 8> Calls;
    for (auto &BB : F) {
      for (auto &I : BB) {
        if (auto *CI = dyn_cast<CallInst>(&I)) {
          Calls.push_back(CI);
        }
      }
    }

    for (CallInst *CI : Calls) {
      BasicBlock *BB = CI->getParent();
      BB->splitBasicBlock(CI, BB->getName() + ".2.0");
      Changed = true;
    }

    return PreservedAnalyses::none();
}
