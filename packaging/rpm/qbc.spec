Name:           qbc
Version:        %{?qbc_version}%{!?qbc_version:0.8.0}
Release:        1%{?dist}
Summary:        QuickBASIC clone compiler
License:        GPL-2.0-only AND GPL-2.0-or-later AND LGPL-2.1-or-later AND Zlib
URL:            https://iki.fi/bisqwit/source/qbc.html
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  gcc-c++ >= 14
BuildRequires:  make >= 4.3
BuildRequires:  re2c
BuildRequires:  python3
# The generated programs are compiled with the system C++ compiler.
Requires:       gcc-c++ >= 14
Recommends:     pkgconfig(sdl2)

%description
qbc translates QuickBASIC programs into C++ and by default runs the C++
compiler to produce native executables. Programs using graphics or sound
also need the SDL2 development files.

%prep
%autosetup

%build
%{?set_build_flags}
%{!?set_build_flags:export CXXFLAGS="%{optflags}"}
sh packaging/common.sh build

%check
sh packaging/common.sh check

%install
sh packaging/common.sh install %{buildroot}

%files
%license COPYING
%{_bindir}/qbc
%{_mandir}/man1/qbc.1*
%{_docdir}/qbc/
