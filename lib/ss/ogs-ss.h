/*
 * Copyright (C) 2026 by Nico Kalis <nico.kalis@uni-rostock.de>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef OGS_SS_H
#define OGS_SS_H

#include "core/ogs-core.h"

#include "SS_Component.h"
#include "SS_ExtensionContainer.h"
#include "SS_FacilityNotSupParam.h"
#include "SS_GSMMAPLocalErrorcode.h"
#include "SS_GSMMAPOperationLocalvalue.h"
#include "SS_GeneralProblem.h"
#include "SS_Invoke.h"
#include "SS_InvokeIdType.h"
#include "SS_InvokeParameter.h"
#include "SS_InvokeProblem.h"
#include "SS_LCS-MOLRArg.h"
#include "SS_LCS-MOLRRes.h"
#include "SS_LocalErrorcode.h"
#include "SS_MAP-ERROR.h"
#include "SS_MAP-OPERATION.h"
#include "SS_OperationLocalvalue.h"
#include "SS_PCS-Extensions.h"
#include "SS_PrivateExtension.h"
#include "SS_PrivateExtensionList.h"
#include "SS_Reject.h"
#include "SS_ReturnError.h"
#include "SS_ReturnErrorParameter.h"
#include "SS_ReturnErrorProblem.h"
#include "SS_ReturnResult.h"
#include "SS_ReturnResultParameter.h"
#include "SS_ReturnResultProblem.h"
#include "SS_asn_constant.h"

#include "asn1c/util/conv.h"
#include "asn1c/util/message.h"

#define OGS_SS_INSIDE

#include "ss/types.h"
#include "ss/message.h"
//#include "ss/encoder.h"
#include "ss/decoder.h"

#undef OGS_SS_INSIDE

#ifdef __cplusplus
extern "C" {
#endif

extern int __ogs_ss_domain;

#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN __ogs_ss_domain

#ifdef __cplusplus
}
#endif

#endif /* OGS_SS_H */
