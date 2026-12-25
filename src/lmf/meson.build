# Copyright (C) 2019-2022 by Sukchan Lee <acetcom@gmail.com>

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

liblmf_sources = files('''
    context.c
    lmf-sm.c
    event.c
    init.c
    timer.c
    sbi-path.c
    pos-method.c

    methods/nr_ecid.c

    nnrf-handler.c
    nrppa-build.c
    nlmf-handler.c
	namf-build.c
	namf-handler.c

	lpp-sm.c
	upp-sm.c

	upp-build.c
	upp-path.c
	lpp-path.c
	lpp-build.c

	lpp-handler.c

	lcsup_server.c
'''.split())

liblmf = static_library('lmf',
    sources : liblmf_sources,
    dependencies : [libnrppa_dep,
		    liblpp_dep,
					libupp_dep,
                    libsbi_dep],
    install : false)

libwolfssl_dep = dependency('wolfssl', version: '>=5.8.2')

liblmf_dep = declare_dependency(
    link_with : liblmf,
    dependencies : [libnrppa_dep,
					liblpp_dep,
					libupp_dep,
                    libsbi_dep,
					libwolfssl_dep])

lmf_sources = files('''
    app.c
    ../main.c
'''.split())

executable('open5gs-lmfd',
    sources : lmf_sources,
    c_args : '-DDEFAULT_CONFIG_FILENAME="@0@/lmf.yaml"'.format(open5gs_sysconfdir),
    include_directories : srcinc,
    dependencies : liblmf_dep,
    install_rpath : libdir,
    install : true)
