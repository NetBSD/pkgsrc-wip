#!@RCD_SCRIPTS_SHELL@
#
# $NetBSD$
#
# PROVIDE: nhrpd
# REQUIRE: NETWORKING
# BEFORE:  DAEMON

$_rc_subr_loaded . /etc/rc.subr

name="nhrpd"
rcvar=$name
command="@PREFIX@/sbin/${name}"

start_cmd="nhrpd_start"
stop_cmd="nhrpd_stop"
status_cmd="nhrpd_status"

nhrpd_get_ifaces()
{
	if [ -n "${nhrpd_interfaces}" ]; then
		echo "${nhrpd_interfaces}"
		return
	fi

	# Fallback to single-instance mode via nhrpd_flags
	for arg in ${nhrpd_flags}; do
		case "${arg}" in
		tun[0-9]*)
			echo "${arg}"
			return
			;;
		esac
	done
}

nhrpd_get_flags()
{
	_if="$1"
	eval "_if_flags=\${nhrpd_${_if}_flags}"
	if [ -n "${_if_flags}" ]; then
		echo "${_if_flags}"
	else
		echo "${nhrpd_flags}"
	fi
}

nhrpd_start()
{
	_ifaces=$(nhrpd_get_ifaces)
	if [ -z "${_ifaces}" ]; then
		err 1 "Configure nhrpd_interfaces or nhrpd_flags in /etc/rc.conf"
	fi

	for _if in ${_ifaces}; do
		_pidfile="/var/run/nhrpd-${_if}.pid"
		_flags=$(nhrpd_get_flags "${_if}")

		if [ -f "${_pidfile}" ] && kill -0 "$(cat "${_pidfile}")" 2>/dev/null; then
			echo "${name} (${_if}) already running."
			continue
		fi

		mkdir -p "/var/chroot/nhrpd-${_if}"
		chmod 0755 "/var/chroot/nhrpd-${_if}"

		echo "Starting ${name} on ${_if}."
		/usr/sbin/daemon -p "${_pidfile}" "${command}" ${_flags} 2>/dev/null || \
			( "${command}" ${_flags} >/var/log/nhrpd-${_if}.log 2>&1 & echo $! > "${_pidfile}" )
	done
}

nhrpd_stop()
{
	_ifaces=$(nhrpd_get_ifaces)
	for _if in ${_ifaces}; do
		_pidfile="/var/run/nhrpd-${_if}.pid"
		if [ -f "${_pidfile}" ]; then
			_pid=$(cat "${_pidfile}")
			if kill -0 "${_pid}" 2>/dev/null; then
				echo "Stopping ${name} on ${_if} (pid ${_pid})."
				kill "${_pid}"
			fi
			rm -f "${_pidfile}"
		fi
	done
}

nhrpd_status()
{
	_ifaces=$(nhrpd_get_ifaces)
	for _if in ${_ifaces}; do
		_pidfile="/var/run/nhrpd-${_if}.pid"
		if [ -f "${_pidfile}" ] && kill -0 "$(cat "${_pidfile}")" 2>/dev/null; then
			echo "${name} (${_if}) is running as pid $(cat "${_pidfile}")."
		else
			echo "${name} (${_if}) is not running."
		fi
	done
}

load_rc_config $name
run_rc_command "$1"
