import subprocess
import ctypes

def is_admin():
    """Check if the script is running with administrator privileges."""
    try:
        return ctypes.windll.shell32.IsUserAnAdmin()
    except:
        return False

def remove_all_paired_bluetooth():
    print("[*] Fetching list of paired Bluetooth devices...")
    powershell_script = r'''
    $devices = Get-PnpDevice -Class Bluetooth -Status OK | Where-Object { $_.FriendlyName -ne $null }
    foreach ($device in $devices) {
        Write-Output "Removing: $($device.FriendlyName)"
        Disable-PnpDevice -InstanceId $device.InstanceId -Confirm:$false -ErrorAction SilentlyContinue
        Remove-PnpDevice -InstanceId $device.InstanceId -Confirm:$false -ErrorAction SilentlyContinue
    }
    '''

    subprocess.run(["powershell", "-Command", powershell_script], shell=True)

if __name__ == "__main__":
    if not is_admin():
        print("[-] Please run this script as administrator.")
    else:
        remove_all_paired_bluetooth()
