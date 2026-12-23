# Copyright (C) 2019 by Sukchan Lee <acetcom@gmail.com>

# This file is part of Open5GS.

# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

libasn1c_ss_sources = files('''
SS_Component.c
SS_ExtensionContainer.c
SS_FacilityNotSupParam.c
SS_GSMMAPLocalErrorcode.c
SS_GSMMAPOperationLocalvalue.c
SS_GeneralProblem.c
SS_Invoke.c
SS_InvokeIdType.c
SS_InvokeParameter.c
SS_InvokeProblem.c
SS_LCS-MOLRArg.c
SS_LCS-MOLRRes.c
SS_LocalErrorcode.c
SS_MAP-ERROR.c
SS_MAP-OPERATION.c
SS_OperationLocalvalue.c
SS_PCS-Extensions.c
SS_PrivateExtension.c
SS_PrivateExtensionList.c
SS_Reject.c
SS_ReturnError.c
SS_ReturnErrorParameter.c
SS_ReturnErrorProblem.c
SS_ReturnResult.c
SS_ReturnResultParameter.c
SS_ReturnResultProblem.c
'''.split())

libasn1c_ss_inc = include_directories('.')

libasn1c_ss = library('ogsasn1c-ss',
    sources : libasn1c_ss_sources,
    version : libogslib_version,
    c_args : libasn1c_common_cc_flags,
    include_directories : libasn1c_ss_inc,
    dependencies : [libasn1c_common_dep, libasn1c_util_dep],
    install : true)

libasn1c_ss_dep = declare_dependency(
    link_with : libasn1c_ss,
    include_directories : libasn1c_ss_inc,
    dependencies : [libasn1c_common_dep, libasn1c_util_dep])
