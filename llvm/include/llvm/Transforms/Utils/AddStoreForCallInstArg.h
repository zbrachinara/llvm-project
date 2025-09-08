#ifndef LLVM_TRANSFORMS_ADDSTOREFORCALLINSTARG_H
#define LLVM_TRANSFORMS_ADDSTOREFORCALLINSTARG_H

#include "llvm/IR/PassManager.h"

namespace llvm {

class ArgStorePass : public PassInfoMixin<ArgStorePass> {
public:
	PreservedAnalyses run(Function &F, FunctionAnalysisManager &AM);
};

}

#endif
