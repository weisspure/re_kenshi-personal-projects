function Test-SerenaNoiseLine {
	param(
		[Parameter(Mandatory = $true)]
		[AllowEmptyString()]
		[string]$Line
	)

	if ($Line -eq "System.Management.Automation.RemoteException") {
		return $true
	}

	$knownNoisyMethods = @(
		"window/logMessage",
		"o#/backgrounddiagnosticstatus",
		"o#/projectdiagnosticstatus",
		"o#/projectconfiguration",
		"o#/projectadded",
		"o#/projectchanged",
		"o#/msbuildprojectdiagnostics"
	)

	foreach ($method in $knownNoisyMethods) {
		if ($Line -like "*Unhandled method '$method'*") {
			return $true
		}
	}

	return $false
}
