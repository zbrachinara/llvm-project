#ifndef LLVM_TRANSFORM_SPLITBLOCKSONCALLINST_H
#define LLVM_TRANSFORM_SPLITBLOCKSONCALLINST_H

#include "llvm/IR/PassManager.h"

namespace llvm {

class SplitBlockOnCallPass : public PassInfoMixin<SplitBlockOnCallPass> {
public:
	PreservedAnalyses run(Function &F, FunctionAnalysisManager &AM);
};

}

#endif

