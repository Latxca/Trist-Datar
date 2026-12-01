[CmdletBinding()]
param(
    [string]$AllowedUser,
    [switch]$RequireDomain,
    [string]$Path
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
$isAdmin = $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
$computer = Get-CimInstance -ClassName Win32_ComputerSystem
$isDomainJoined = [bool]$computer.PartOfDomain
$currentAccount = $identity.Name
$currentSid = $identity.User.Value
$domainName = if ($isDomainJoined) { $computer.Domain } else { $env:COMPUTERNAME }

$result = [ordered]@{
    ComputerName = $env:COMPUTERNAME
    CurrentUser = $currentAccount
    UserSid = $currentSid
    IsAdministrator = $isAdmin
    IsDomainJoined = $isDomainJoined
    DomainOrWorkgroup = $domainName
    Passed = $true
    Checks = @()
}

$result.Checks += [ordered]@{
    Name = "Administrator privileges"
    Passed = $isAdmin
    Detail = if ($isAdmin) { "The current Windows token is elevated for administrator operations." } else { "The current user is not an administrator." }
}

$domainCheckPassed = -not $RequireDomain -or $isDomainJoined
$result.Checks += [ordered]@{
    Name = "Domain membership"
    Passed = $domainCheckPassed
    Detail = if ($isDomainJoined) { "This device is joined to '$($computer.Domain)'." } elseif ($RequireDomain) { "A domain-joined device is required, but this device is in a workgroup." } else { "This device is not domain joined; the check was informational." }
}

if ($AllowedUser) {
    $allowedCheckPassed = $currentAccount.Equals($AllowedUser, [StringComparison]::OrdinalIgnoreCase)
    $result.Checks += [ordered]@{
        Name = "Approved Windows account"
        Passed = $allowedCheckPassed
        Detail = if ($allowedCheckPassed) { "The current account matches the configured account." } else { "The current account does not match '$AllowedUser'." }
    }
} else {
    $result.Checks += [ordered]@{
        Name = "Approved Windows account"
        Passed = $true
        Detail = "No account allow-list was supplied; use -AllowedUser to require one."
    }
}

if ($Path) {
    $item = Get-Item -LiteralPath $Path -Force
    $acl = Get-Acl -LiteralPath $Path
    $result.PathInspection = [ordered]@{
        Path = $item.FullName
        Owner = $acl.Owner
        AccessRuleCount = @($acl.Access).Count
    }
}

$result.Passed = @($result.Checks | Where-Object { -not $_.Passed }).Count -eq 0
$result | ConvertTo-Json -Depth 5
if (-not $result.Passed) { exit 1 }
