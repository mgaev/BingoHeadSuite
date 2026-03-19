http://files.portaudio.com/download.html
April 6, 2021 - tag v19.7.0

ASIO - https://new.steinberg.net/developers/
----------------------------------------

How to solve ksguid.lib linker error
LINK : fatal error LNK1104: cannot open file 'ksguid.lib'

https://stackoverflow.com/questions/29550887/cant-build-portaudio-lnk1104-cannot-open-file-ksguid-lib


----------------------------------------
You can get the ksguid.lib-file from the Windows 7 SDK. It might even already be installed on your computer. It's best to use the explorer to find it (probably C:\Program Files (x86)\Microsoft SDKs\Windows\v7.1A\Lib\x64).

When you found it, go back to Visual Studio and go to Project > Properties > Configuration-Properties > Linker > Input, then click on the little arrow on the right of Additional Dependencies and choose edit:
What-To-Click

Enter the absolute filepath to ksguid.lib. Make sure that you surrounded it with "-s and that you put a ; at the end. (Throws an error without a usable description otherwise - Microsoft as we know it.)

----------------------------------------
ksguid.lib is included in the Windows 7, 8, 8.1, and windows 10 sdk. The answer provided by @Nearoo is perfectly valid. This alternative answer involves modifying what directories the portaudio Visual Studio project looks for library files.

For reference, I'm using Visual Studio 2013 on a Windows 8.1 PC.
Navigate to: Project -> Properties -> VC++ Directories At the top of the window,

    change Configuration to "All Configurations".
    change Platform to "All Platforms"

    In the "Library Directories" portion, add the following path:

    $(WindowsSdkDir)\Lib\winv6.3\km\$(PlatformTarget)\

This nice thing is that this one path uses macros so it will work with Debug, Release, 32 bit and 64 bit builds of portaudio.
----------------------------------------