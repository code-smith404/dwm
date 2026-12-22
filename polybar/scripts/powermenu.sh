#!/usr/bin/env bash

# Power menu adapted from adi1090x/polybar-themes (hack).
set -u

dir="$HOME/.config/polybar/scripts/rofi"
uptime=$(uptime -p | sed -e 's/up //g')

shutdown="Shutdown"
reboot="Restart"
logout="Logout"
suspend="Sleep"
options="$suspend\n$logout\n$reboot\n$shutdown"

confirm_exit() {
	rofi -dmenu -no-config -i -no-fixed-num-lines \
		-p "Are You Sure? : " -theme "$dir/confirm.rasi"
}

msg() {
	rofi -no-config -theme "$dir/message.rasi" \
		-e "Available Options - yes / y / no / n"
}

chosen=$(printf '%b' "$options" | rofi -no-config -theme "$dir/powermenu.rasi" \
	-p "Uptime: $uptime" -dmenu -selected-row 0)

case "$chosen" in
	"$shutdown") action=poweroff ;;
	"$reboot")   action=reboot ;;
	"$suspend")  action=suspend ;;
	"$logout")   action=logout ;;
	*)           exit 0 ;;
esac

# Do not background this command substitution: rofi's answer is needed here.
ans=$(confirm_exit)
case "${ans,,}" in
	yes|y)
		if [ "$action" = logout ]; then
			pkill -TERM -x dwm
		else
			systemctl "$action"
		fi
		;;
	no|n) exit 0 ;;
	*)    msg ;;
esac
