#pragma once

#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <vector>

namespace rex::graphics::gta4_native {

struct SpirvUboCleanupResult {
  std::vector<uint32_t> words;
  uint32_t removed_instructions = 0;
  bool stripped_physical_storage_buffer = false;
  bool stripped_int64 = false;
  bool stripped_runtime_descriptor_array = false;
};

inline std::optional<SpirvUboCleanupResult> CleanupSpirvAfterUboRewrite(
    const std::vector<uint32_t>& in) {
  constexpr uint32_t kMagic = 0x07230203u;
  constexpr uint16_t kOpUndef = 1, kOpSource = 3, kOpSourceExtension = 4, kOpName = 5,
                     kOpMemberName = 6, kOpString = 7, kOpLine = 8, kOpExtension = 10,
                     kOpExtInstImport = 11, kOpExtInst = 12, kOpMemoryModel = 14,
                     kOpEntryPoint = 15, kOpExecutionMode = 16, kOpCapability = 17,
                     kOpTypeBool = 20, kOpTypeInt = 21, kOpTypeFloat = 22, kOpTypeVector = 23,
                     kOpTypeMatrix = 24, kOpTypeImage = 25, kOpTypeSampler = 26,
                     kOpTypeSampledImage = 27, kOpTypeArray = 28, kOpTypeRuntimeArray = 29,
                     kOpTypeStruct = 30, kOpTypeOpaque = 31, kOpTypePointer = 32,
                     kOpTypeFunction = 33, kOpTypeForwardPointer = 39, kOpConstantTrue = 41,
                     kOpConstantFalse = 42, kOpConstant = 43, kOpConstantComposite = 44,
                     kOpConstantSampler = 45, kOpConstantNull = 46, kOpSpecConstantTrue = 48,
                     kOpSpecConstantFalse = 49, kOpSpecConstant = 50,
                     kOpSpecConstantComposite = 51, kOpSpecConstantOp = 52, kOpFunction = 54,
                     kOpFunctionParameter = 55, kOpFunctionEnd = 56, kOpFunctionCall = 57,
                     kOpVariable = 59, kOpImageTexelPointer = 60, kOpLoad = 61, kOpStore = 62,
                     kOpCopyMemory = 63, kOpCopyMemorySized = 64, kOpAccessChain = 65,
                     kOpInBoundsAccessChain = 66, kOpPtrAccessChain = 67, kOpArrayLength = 68,
                     kOpGenericPtrMemSemantics = 69, kOpInBoundsPtrAccessChain = 70,
                     kOpDecorate = 71, kOpMemberDecorate = 72, kOpVectorExtractDynamic = 77,
                     kOpVectorInsertDynamic = 78, kOpVectorShuffle = 79,
                     kOpCompositeConstruct = 80, kOpCompositeExtract = 81,
                     kOpCompositeInsert = 82, kOpCopyObject = 83, kOpTranspose = 84,
                     kOpSampledImage = 86, kOpImageWrite = 99, kOpImage = 100,
                     kOpImageQueryFormat = 101, kOpImageQueryOrder = 102,
                     kOpImageQuerySizeLod = 103, kOpImageQuerySize = 104, kOpImageQueryLod = 105,
                     kOpImageQueryLevels = 106, kOpImageQuerySamples = 107,
                     kOpConvertFToU = 109, kOpConvertUToPtr = 120, kOpBitcast = 124,
                     kOpSNegate = 126, kOpFNegate = 127, kOpIAdd = 128, kOpFAdd = 129,
                     kOpISub = 130, kOpFSub = 131, kOpIMul = 132, kOpFMul = 133, kOpUDiv = 134,
                     kOpSDiv = 135, kOpFDiv = 136, kOpUMod = 137, kOpSRem = 138, kOpSMod = 139,
                     kOpFRem = 140, kOpFMod = 141, kOpVectorTimesScalar = 142,
                     kOpMatrixTimesScalar = 143, kOpVectorTimesMatrix = 144,
                     kOpMatrixTimesVector = 145, kOpMatrixTimesMatrix = 146,
                     kOpOuterProduct = 147, kOpDot = 148, kOpIAddCarry = 149,
                     kOpISubBorrow = 150, kOpUMulExtended = 151, kOpSMulExtended = 152,
                     kOpAny = 154, kOpAll = 155, kOpIsNan = 156, kOpIsInf = 157,
                     kOpIsFinite = 158, kOpIsNormal = 159, kOpSignBitSet = 160,
                     kOpLessOrGreater = 161, kOpOrdered = 162, kOpUnordered = 163,
                     kOpLogicalEqual = 164, kOpLogicalNotEqual = 165, kOpLogicalOr = 166,
                     kOpLogicalAnd = 167, kOpLogicalNot = 168, kOpSelect = 169, kOpIEqual = 170,
                     kOpINotEqual = 171, kOpUGreaterThan = 172, kOpSGreaterThan = 173,
                     kOpUGreaterThanEqual = 174, kOpSGreaterThanEqual = 175,
                     kOpULessThan = 176, kOpSLessThan = 177, kOpULessThanEqual = 178,
                     kOpSLessThanEqual = 179, kOpFOrdEqual = 180, kOpFUnordEqual = 181,
                     kOpFOrdNotEqual = 182, kOpFUnordNotEqual = 183, kOpFOrdLessThan = 184,
                     kOpFUnordLessThan = 185, kOpFOrdGreaterThan = 186,
                     kOpFUnordGreaterThan = 187, kOpFOrdLessThanEqual = 188,
                     kOpFUnordLessThanEqual = 189, kOpFOrdGreaterThanEqual = 190,
                     kOpFUnordGreaterThanEqual = 191, kOpShiftRightLogical = 194,
                     kOpShiftRightArithmetic = 195, kOpShiftLeftLogical = 196,
                     kOpBitwiseOr = 197, kOpBitwiseXor = 198, kOpBitwiseAnd = 199,
                     kOpNot = 200, kOpBitFieldInsert = 201, kOpBitFieldSExtract = 202,
                     kOpBitFieldUExtract = 203, kOpBitReverse = 204, kOpBitCount = 205,
                     kOpDPdx = 207, kOpDPdy = 208, kOpFwidth = 209, kOpDPdxFine = 210,
                     kOpDPdyFine = 211, kOpFwidthFine = 212, kOpDPdxCoarse = 213,
                     kOpDPdyCoarse = 214, kOpFwidthCoarse = 215, kOpEmitVertex = 218,
                     kOpEndPrimitive = 219, kOpEmitStreamVertex = 220,
                     kOpEndStreamPrimitive = 221, kOpControlBarrier = 224, kOpMemoryBarrier = 225,
                     kOpAtomicLoad = 227, kOpAtomicStore = 228, kOpAtomicExchange = 229,
                     kOpAtomicCompareExchange = 230, kOpAtomicCompareExchangeWeak = 231,
                     kOpAtomicIIncrement = 232, kOpAtomicIDecrement = 233, kOpAtomicIAdd = 234,
                     kOpAtomicISub = 235, kOpAtomicSMin = 236, kOpAtomicUMin = 237,
                     kOpAtomicSMax = 238, kOpAtomicUMax = 239, kOpAtomicAnd = 240,
                     kOpAtomicOr = 241, kOpAtomicXor = 242, kOpPhi = 245, kOpLoopMerge = 246,
                     kOpSelectionMerge = 247, kOpLabel = 248, kOpBranch = 249,
                     kOpBranchConditional = 250, kOpSwitch = 251, kOpKill = 252,
                     kOpReturn = 253, kOpReturnValue = 254, kOpUnreachable = 255,
                     kOpImageSparseSampleImplicitLod = 305, kOpImageSparseTexelsResident = 316,
                     kOpNoLine = 317, kOpModuleProcessed = 330, kOpExecutionModeId = 331,
                     kOpDecorateId = 332, kOpCopyLogical = 400, kOpPtrEqual = 401,
                     kOpPtrNotEqual = 402, kOpPtrDiff = 403, kOpTerminateInvocation = 4416,
                     kOpDemoteToHelperInvocation = 5380, kOpDecorateString = 5632,
                     kOpMemberDecorateString = 5633;
  constexpr uint32_t kStorageClassInput = 1, kStorageClassOutput = 3,
                     kStorageClassPhysicalStorageBuffer = 5349;
  constexpr uint32_t kCapabilityInt64 = 11, kCapabilityClipDistance = 32,
                     kCapabilityCullDistance = 33, kCapabilityImageQuery = 50,
                     kCapabilityRuntimeDescriptorArray = 5302,
                     kCapabilityPhysicalStorageBufferAddresses = 5347,
                     kAddressingModelPhysicalStorageBuffer64 = 5348;
  constexpr uint32_t kDecorationBuiltIn = 11;
  constexpr uint32_t kBuiltInClipDistance = 3, kBuiltInCullDistance = 4;
  constexpr uint32_t kMemoryAccessVolatile = 1;
  constexpr uint32_t kMemoryAccessAligned = 2;
  constexpr uint32_t kMemoryAccessMakePointerAvailable = 8;
  constexpr uint32_t kMemoryAccessMakePointerVisible = 16;

  if (in.size() < 5 || in[0] != kMagic) return std::nullopt;

  struct Inst {
    uint16_t op = 0;
    std::vector<uint32_t> w;
  };
  std::vector<Inst> insts;
  insts.reserve(in.size() / 4);
  for (size_t i = 5; i < in.size();) {
    const uint32_t count = in[i] >> 16;
    if (!count || i + count > in.size()) return std::nullopt;
    Inst inst;
    inst.op = uint16_t(in[i] & 0xFFFF);
    inst.w.assign(in.begin() + std::ptrdiff_t(i), in.begin() + std::ptrdiff_t(i + count));
    insts.push_back(std::move(inst));
    i += count;
  }

  auto is_type_op = [](uint16_t op) { return op >= 19 && op <= 38; };
  auto is_constant_op = [](uint16_t op) { return op >= 41 && op <= 52; };
  auto is_annotation_op = [](uint16_t op) {
    return op == kOpName || op == kOpMemberName || op == kOpDecorate ||
           op == kOpMemberDecorate || op == kOpDecorateId || op == kOpDecorateString ||
           op == kOpMemberDecorateString;
  };
  auto is_no_result_op = [](uint16_t op) {
    switch (op) {
      case 0:
      case 2:
      case kOpSource:
      case kOpSourceExtension:
      case kOpName:
      case kOpMemberName:
      case kOpLine:
      case kOpExtension:
      case kOpMemoryModel:
      case kOpEntryPoint:
      case kOpExecutionMode:
      case kOpCapability:
      case kOpTypeForwardPointer:
      case kOpFunctionEnd:
      case kOpStore:
      case kOpCopyMemory:
      case kOpCopyMemorySized:
      case kOpDecorate:
      case kOpMemberDecorate:
      case 74:
      case 75:
      case kOpImageWrite:
      case kOpEmitVertex:
      case kOpEndPrimitive:
      case kOpEmitStreamVertex:
      case kOpEndStreamPrimitive:
      case kOpControlBarrier:
      case kOpMemoryBarrier:
      case kOpAtomicStore:
      case kOpLoopMerge:
      case kOpSelectionMerge:
      case kOpBranch:
      case kOpBranchConditional:
      case kOpSwitch:
      case kOpKill:
      case kOpReturn:
      case kOpReturnValue:
      case kOpUnreachable:
      case kOpNoLine:
      case kOpModuleProcessed:
      case kOpExecutionModeId:
      case kOpDecorateId:
      case kOpTerminateInvocation:
      case kOpDemoteToHelperInvocation:
      case kOpDecorateString:
      case kOpMemberDecorateString:
        return true;
      default:
        return false;
    }
  };
  auto is_removable_result_op = [](uint16_t op) {
    if (op == kOpUndef || op == kOpExtInst || op == kOpImageTexelPointer || op == kOpLoad ||
        op == kOpAccessChain || op == kOpInBoundsAccessChain || op == kOpPtrAccessChain ||
        op == kOpArrayLength || op == kOpGenericPtrMemSemantics ||
        op == kOpInBoundsPtrAccessChain || op == kOpVectorExtractDynamic ||
        op == kOpVectorInsertDynamic || op == kOpVectorShuffle ||
        op == kOpCompositeConstruct || op == kOpCompositeExtract ||
        op == kOpCompositeInsert || op == kOpCopyObject || op == kOpTranspose ||
        op == kOpSampledImage || (op >= 87 && op <= 98) || op == kOpImage ||
        (op >= kOpImageQueryFormat && op <= kOpImageQuerySamples) ||
        (op >= kOpConvertFToU && op <= kOpBitcast) ||
        (op >= kOpSNegate && op <= kOpBitCount) || (op >= kOpDPdx && op <= kOpFwidthCoarse) ||
        (op >= kOpImageSparseSampleImplicitLod && op <= kOpImageSparseTexelsResident) ||
        op == kOpPhi || op == kOpCopyLogical || op == kOpPtrEqual || op == kOpPtrNotEqual ||
        op == kOpPtrDiff) {
      return true;
    }
    return false;
  };

  const uint32_t bound = in[3];
  std::vector<int32_t> def_inst(bound, -1);
  std::vector<uint32_t> def_id(insts.size(), 0);
  for (size_t i = 0; i < insts.size(); ++i) {
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    uint32_t id = 0;
    if (is_no_result_op(op)) {
      id = 0;
    } else if (is_annotation_op(op)) {
      id = 0;
    } else if (op == kOpString || op == kOpExtInstImport || op == kOpLabel) {
      id = w.size() > 1 ? w[1] : 0;
    } else if (is_type_op(op)) {
      id = w.size() > 1 ? w[1] : 0;
    } else if (is_constant_op(op)) {
      id = w.size() > 2 ? w[2] : 0;
    } else {
      id = w.size() > 2 ? w[2] : 0;
    }
    if (!id) continue;
    if (id >= bound) return std::nullopt;
    if (def_inst[id] >= 0) return std::nullopt;
    def_inst[id] = int32_t(i);
    def_id[i] = id;
  }

  std::vector<std::vector<uint32_t>> uses(insts.size());
  for (size_t i = 0; i < insts.size(); ++i) {
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    auto add = [&](size_t k) {
      if (k < w.size() && w[k]) uses[i].push_back(w[k]);
    };
    auto add_range = [&](size_t first, size_t end) {
      for (size_t k = first; k < end && k < w.size(); ++k) add(k);
    };
    auto add_memory_operands = [&](size_t mask_index) {
      if (mask_index >= w.size()) return;
      const uint32_t mask = w[mask_index];
      size_t k = mask_index + 1;
      if (mask & kMemoryAccessAligned) ++k;
      if (mask & kMemoryAccessMakePointerAvailable) {
        add(k);
        ++k;
      }
      if (mask & kMemoryAccessMakePointerVisible) {
        add(k);
        ++k;
      }
      add_range(k, w.size());
    };
    if (is_annotation_op(op) || op == kOpName || op == kOpMemberName || op == kOpExtension ||
        op == kOpCapability || op == kOpMemoryModel || op == kOpTypeForwardPointer ||
        op == kOpSourceExtension || op == kOpModuleProcessed || op == kOpString ||
        op == kOpExtInstImport || op == kOpFunctionEnd || op == kOpNoLine || op == kOpLabel ||
        op == kOpLine || op == kOpSource || op == 2) {
      continue;
    }
    if (op == kOpEntryPoint) {
      add(2);
      continue;
    }
    if (op == kOpExecutionMode) {
      add(1);
      continue;
    }
    if (op == kOpExecutionModeId) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpExtInst) {
      add(1);
      add(3);
      add_range(5, w.size());
      continue;
    }
    if (is_type_op(op)) {
      switch (op) {
        case kOpTypeVector:
        case kOpTypeMatrix:
        case kOpTypeImage:
        case kOpTypeSampledImage:
        case kOpTypeRuntimeArray:
          add(2);
          break;
        case kOpTypeArray:
          add(2);
          add(3);
          break;
        case kOpTypeStruct:
          add_range(2, w.size());
          break;
        case kOpTypePointer:
          add(3);
          break;
        case kOpTypeFunction:
          add_range(2, w.size());
          break;
        default:
          break;
      }
      continue;
    }
    if (is_constant_op(op)) {
      add(1);
      if (op == kOpConstantComposite || op == kOpSpecConstantComposite)
        add_range(3, w.size());
      else if (op == kOpSpecConstantOp)
        add_range(4, w.size());
      continue;
    }
    if (op == kOpFunction) {
      add(1);
      add(4);
      continue;
    }
    if (op == kOpFunctionParameter) {
      add(1);
      continue;
    }
    if (op == kOpFunctionCall) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpVariable) {
      add(1);
      if (w.size() > 4) add(4);
      continue;
    }
    if (op == kOpUndef) {
      add(1);
      continue;
    }
    if (op == kOpLoad) {
      add(1);
      add(3);
      add_memory_operands(4);
      continue;
    }
    if (op == kOpStore) {
      add(1);
      add(2);
      add_memory_operands(3);
      continue;
    }
    if (op == kOpCopyMemory || op == kOpCopyMemorySized) {
      add_range(1, w.size());
      continue;
    }
    if (op == kOpAccessChain || op == kOpInBoundsAccessChain || op == kOpPtrAccessChain ||
        op == kOpInBoundsPtrAccessChain) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpArrayLength || op == kOpGenericPtrMemSemantics) {
      add(1);
      add(3);
      continue;
    }
    if (op == kOpImageTexelPointer) {
      add(1);
      add_range(3, 6);
      continue;
    }
    if (op == kOpVectorExtractDynamic) {
      add(1);
      add(3);
      add(4);
      continue;
    }
    if (op == kOpVectorInsertDynamic) {
      add(1);
      add(3);
      add(4);
      add(5);
      continue;
    }
    if (op == kOpVectorShuffle) {
      add(1);
      add(3);
      add(4);
      continue;
    }
    if (op == kOpCompositeConstruct) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpCompositeExtract) {
      add(1);
      add(3);
      continue;
    }
    if (op == kOpCompositeInsert) {
      add(1);
      add(3);
      add(4);
      continue;
    }
    if (op == kOpCopyObject || op == kOpTranspose || op == kOpCopyLogical) {
      add(1);
      add(3);
      continue;
    }
    if (op == kOpSampledImage) {
      add(1);
      add(3);
      add(4);
      continue;
    }
    if ((op >= 87 && op <= 98) || (op >= kOpImageSparseSampleImplicitLod && op <= 316)) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpImageWrite) {
      add_range(1, w.size());
      continue;
    }
    if (op == kOpImage) {
      add(1);
      add(3);
      continue;
    }
    if (op >= kOpImageQueryFormat && op <= kOpImageQuerySamples) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op >= kOpConvertFToU && op <= kOpBitcast) {
      add(1);
      add(3);
      continue;
    }
    if (op >= kOpSNegate && op <= kOpFwidthCoarse) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpPhi) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpLoopMerge) {
      add(1);
      add(2);
      continue;
    }
    if (op == kOpSelectionMerge) {
      add(1);
      continue;
    }
    if (op == kOpBranch) {
      add(1);
      continue;
    }
    if (op == kOpBranchConditional) {
      add(1);
      add(2);
      add(3);
      continue;
    }
    if (op == kOpSwitch) {
      add(1);
      add(2);
      add_range(3, w.size());
      continue;
    }
    if (op == kOpReturnValue) {
      add(1);
      continue;
    }
    if (op == kOpKill || op == kOpReturn || op == kOpUnreachable ||
        op == kOpTerminateInvocation || op == kOpDemoteToHelperInvocation ||
        op == kOpEmitVertex || op == kOpEndPrimitive || op == kOpEmitStreamVertex ||
        op == kOpEndStreamPrimitive) {
      continue;
    }
    if (op == kOpControlBarrier || op == kOpMemoryBarrier) {
      add_range(1, w.size());
      continue;
    }
    if (op == kOpAtomicStore) {
      add_range(1, w.size());
      continue;
    }
    if (op >= kOpAtomicLoad && op <= kOpAtomicXor) {
      add(1);
      add_range(3, w.size());
      continue;
    }
    add_range(1, w.size());
  }

  std::vector<uint8_t> inst_live(insts.size(), 0);
  std::vector<size_t> work;
  work.reserve(insts.size());
  auto mark_inst = [&](size_t index) {
    if (inst_live[index]) return;
    inst_live[index] = 1;
    work.push_back(index);
  };
  auto live_id = [&](uint32_t id) {
    return id < bound && def_inst[id] >= 0 && inst_live[size_t(def_inst[id])];
  };
  for (size_t i = 0; i < insts.size(); ++i) {
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    if (is_annotation_op(op)) continue;
    if (op == kOpTypeForwardPointer || is_type_op(op) || is_constant_op(op) ||
        op == kOpExtInstImport) {
      continue;
    }
    bool root = false;
    if (op == kOpFunction || op == kOpFunctionParameter || op == kOpFunctionEnd ||
        op == kOpLabel || op == kOpEntryPoint || op == kOpExecutionMode ||
        op == kOpExecutionModeId || op == kOpCapability || op == kOpExtension ||
        op == kOpMemoryModel || op == kOpSource || op == kOpSourceExtension ||
        op == kOpModuleProcessed || op == kOpString || op == kOpLine || op == kOpNoLine ||
        op == 2) {
      root = true;
    } else if (op == kOpVariable) {
      root = w.size() > 3 && (w[3] == kStorageClassInput || w[3] == kStorageClassOutput);
    } else if (is_removable_result_op(op)) {
      if (op == kOpLoad && w.size() > 4 && (w[4] & kMemoryAccessVolatile)) root = true;
    } else {
      root = true;
    }
    if (root) mark_inst(i);
  }
  for (size_t q = 0; q < work.size(); ++q) {
    const size_t index = work[q];
    for (uint32_t id : uses[index]) {
      if (id < bound && def_inst[id] >= 0) mark_inst(size_t(def_inst[id]));
    }
  }
  auto kept = [&](size_t i) {
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    if (is_annotation_op(op)) return w.size() > 1 && live_id(w[1]);
    if (op == kOpTypeForwardPointer) return w.size() > 1 && live_id(w[1]);
    return inst_live[i] != 0;
  };

  bool has_psb = false;
  bool has_int64_type = false;
  bool has_runtime_array = false;
  bool has_image_query = false;
  bool has_other_descriptor_capability = false;
  bool has_clip_distance = false;
  bool has_cull_distance = false;
  bool has_descriptor_decoration = false;
  for (size_t i = 0; i < insts.size(); ++i) {
    if (!kept(i)) continue;
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    if (op == kOpTypePointer && w.size() > 3 &&
        w[2] == kStorageClassPhysicalStorageBuffer) {
      has_psb = true;
    }
    if (op == kOpTypeForwardPointer && w.size() > 3 &&
        w[2] == kStorageClassPhysicalStorageBuffer) {
      has_psb = true;
    }
    if (op == kOpTypeInt && w.size() > 2 && w[2] == 64) has_int64_type = true;
    if (op == kOpTypeRuntimeArray) has_runtime_array = true;
    if (op >= kOpImageQueryFormat && op <= kOpImageQuerySamples) has_image_query = true;
    if (op == kOpCapability && w.size() > 1) {
      const uint32_t cap = w[1];
      if (cap >= 5301 && cap <= 5312 && cap != kCapabilityRuntimeDescriptorArray)
        has_other_descriptor_capability = true;
    }
    if (op == kOpDecorate && w.size() >= 4) {
      if (w[2] == kDecorationBuiltIn && w[3] == kBuiltInClipDistance)
        has_clip_distance = true;
      if (w[2] == kDecorationBuiltIn && w[3] == kBuiltInCullDistance)
        has_cull_distance = true;
      if (w[2] >= 5300 && w[2] <= 5312) has_descriptor_decoration = true;
    }
    if (op == kOpMemberDecorate && w.size() >= 5) {
      if (w[3] == kDecorationBuiltIn && w[4] == kBuiltInClipDistance)
        has_clip_distance = true;
      if (w[3] == kDecorationBuiltIn && w[4] == kBuiltInCullDistance)
        has_cull_distance = true;
      if (w[3] >= 5300 && w[3] <= 5312) has_descriptor_decoration = true;
    }
  }
  const bool keep_descriptor_indexing_extension =
      has_runtime_array || has_other_descriptor_capability || has_descriptor_decoration;

  SpirvUboCleanupResult result;
  std::vector<uint32_t>& out = result.words;
  out.reserve(in.size());
  out.insert(out.end(), in.begin(), in.begin() + 5);
  bool changed = false;
  uint32_t removed = 0;
  auto emit_raw = [&](const std::vector<uint32_t>& w) {
    out.insert(out.end(), w.begin(), w.end());
  };
  for (size_t i = 0; i < insts.size(); ++i) {
    if (!kept(i)) {
      ++removed;
      changed = true;
      continue;
    }
    const Inst& inst = insts[i];
    const uint16_t op = inst.op;
    const auto& w = inst.w;
    if (op == kOpCapability && w.size() > 1) {
      const uint32_t cap = w[1];
      if (cap == kCapabilityInt64 && !has_int64_type) {
        result.stripped_int64 = true;
        ++removed;
        changed = true;
        continue;
      }
      if (cap == kCapabilityPhysicalStorageBufferAddresses && !has_psb) {
        result.stripped_physical_storage_buffer = true;
        ++removed;
        changed = true;
        continue;
      }
      if (cap == kCapabilityRuntimeDescriptorArray && !has_runtime_array) {
        result.stripped_runtime_descriptor_array = true;
        ++removed;
        changed = true;
        continue;
      }
      if (cap == kCapabilityImageQuery && !has_image_query) {
        ++removed;
        changed = true;
        continue;
      }
      if (cap == kCapabilityClipDistance && !has_clip_distance) {
        ++removed;
        changed = true;
        continue;
      }
      if (cap == kCapabilityCullDistance && !has_cull_distance) {
        ++removed;
        changed = true;
        continue;
      }
    }
    if (op == kOpExtension && w.size() > 1) {
      std::string extension;
      for (size_t k = 1; k < w.size(); ++k) {
        char bytes[4];
        memcpy(bytes, &w[k], sizeof(bytes));
        bool terminated = false;
        for (char byte : bytes) {
          if (byte == '\0') {
            terminated = true;
            break;
          }
          extension.push_back(byte);
        }
        if (terminated) break;
      }
      if (!has_psb && extension == "SPV_KHR_physical_storage_buffer") {
        result.stripped_physical_storage_buffer = true;
        ++removed;
        changed = true;
        continue;
      }
      if (!keep_descriptor_indexing_extension &&
          extension == "SPV_EXT_descriptor_indexing") {
        ++removed;
        changed = true;
        continue;
      }
    }
    if (op == kOpMemoryModel && w.size() > 2) {
      std::vector<uint32_t> copy = w;
      if (copy[1] == kAddressingModelPhysicalStorageBuffer64 && !has_psb) {
        copy[1] = 0;
        result.stripped_physical_storage_buffer = true;
        changed = true;
      }
      emit_raw(copy);
      continue;
    }
    if (op == kOpEntryPoint) {
      size_t interface_index = 3;
      while (interface_index < w.size()) {
        const uint32_t word = w[interface_index++];
        if ((word & 0xFFu) == 0 || (word & 0xFF00u) == 0 ||
            (word & 0xFF0000u) == 0 || (word & 0xFF000000u) == 0) {
          break;
        }
      }
      if (interface_index < w.size()) {
        std::vector<uint32_t> filtered;
        filtered.reserve(w.size());
        filtered.push_back(0);
        filtered.insert(filtered.end(), w.begin() + 1,
                        w.begin() + std::ptrdiff_t(interface_index));
        for (size_t k = interface_index; k < w.size(); ++k) {
          const uint32_t id = w[k];
          if (id < bound && def_inst[id] >= 0 && kept(size_t(def_inst[id])))
            filtered.push_back(id);
        }
        if (filtered.size() != w.size()) {
          filtered[0] = uint32_t(filtered.size()) << 16 | op;
          emit_raw(filtered);
          changed = true;
          continue;
        }
      }
    }
    emit_raw(w);
  }
  if (!changed && removed == 0) return std::nullopt;
  result.removed_instructions = removed;
  return result;
}

}  // namespace rex::graphics::gta4_native
