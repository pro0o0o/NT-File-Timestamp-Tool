#include <phnt_windows.h>
#include <phnt.h>
#include <stdio.h>
#include <stdlib.h>
#pragma comment(lib, "ntdll")
int __cdecl atoi(_In_z_ char const* _String);
extern PRTL_USER_PROCESS_PARAMETERS ProcessParame(VOID);
NTSTATUS SetCreateTime(HANDLE hFile, LARGE_INTEGER createTime, INT mode) {
	FILE_BASIC_INFORMATION fAllInfo;
	IO_STATUS_BLOCK ioStatus;
	NTSTATUS status = NtQueryInformationFile(hFile, &ioStatus, &fAllInfo,
		sizeof(fAllInfo), FileBasicInformation);
	if (!NT_SUCCESS(status)) {
		printf("NtSetInformationFile Got An error 0x%X", status);
	}
	switch (mode) {
	case 1:
		fAllInfo.CreationTime = createTime;
		break;
	case 2:
		fAllInfo.LastWriteTime = createTime;
		break;
	case 3:
		fAllInfo.LastAccessTime = createTime;
		fAllInfo.ChangeTime = createTime;
		break;
	case 4:
		fAllInfo.LastWriteTime = createTime;
		fAllInfo.LastAccessTime = createTime;
		fAllInfo.ChangeTime = createTime;
		fAllInfo.CreationTime = createTime;
		break;
	default:
		return STATUS_INVALID_PARAMETER;
	}

	status = NtSetInformationFile(hFile, &ioStatus, &fAllInfo,
		sizeof(fAllInfo), FileBasicInformation);
	if (!NT_SUCCESS(status)) {
		printf("NtSetInformationFile Got An error 0x%X", status);
	}
	return status;
}

INT wmain(INT argc, const WCHAR* argv[]) {
	if (argc < 11) {
		printf("Syntax : Program.exe [ File Name ( In The Same Path ) ] [ + OR - ]  [ Time : Seconds, Minutes, Hours, Days, Months, Years ] Mode : [ 1 OR 2 OR 3 OR 4 ] Type : [ 1 : FILE, 2 : DIR ] ");
		return -1;
	}
	const WCHAR* FilePath = argv[1];
	WCHAR AllPath[512];
	UNICODE_STRING uStringCurrentDir = ProcessParame()->CurrentDirectory.DosPath;
	INT number = swprintf(AllPath, 512, L"\\??\\%wZ\%s", uStringCurrentDir, FilePath);
	AllPath[number] = L'\0';
	INT seconds = _wtoi(argv[3]);
	INT minutes = _wtoi(argv[4]);
	INT hours = _wtoi(argv[5]);
	INT days = _wtoi(argv[6]);
	INT months = _wtoi(argv[7]);
	INT years = _wtoi(argv[8]);
	INT mode = _wtoi(argv[9]);
	INT type = _wtoi(argv[10]);
	
	HANDLE hFile = NULL;
	UNICODE_STRING uString;
	NTSTATUS Status = 0x0;
	RtlInitUnicodeString(&uString, AllPath);
	OBJECT_ATTRIBUTES oAttr = RTL_CONSTANT_OBJECT_ATTRIBUTES(&uString, 0);
	IO_STATUS_BLOCK iStatusBlock;

	Status = NtOpenFile(&hFile, FILE_WRITE_ATTRIBUTES | FILE_READ_ATTRIBUTES | SYNCHRONIZE, &oAttr, &iStatusBlock, 0,type == 2 ? FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT : FILE_SYNCHRONOUS_IO_NONALERT);
	
	if (!NT_SUCCESS(Status)) {
		printf("Failed to open file with status: 0x%X\n", Status);
		return -1;
	}
	LARGE_INTEGER time;
	NtQuerySystemTime(&time);
	if (wcscmp(argv[2], L"+") == 0) {
		time.QuadPart += (10000000ULL * seconds) + (10000000ULL * 60 * minutes) + (10000000ULL * 60 * 60 * hours) + (10000000ULL * 60 * 60 * 24 * days) + (10000000ULL * 60 * 60 * 24 * 30 * months) + (10000000ULL * 60 * 60 * 24 * 365 * years);
	}
	else if (wcscmp(argv[2], L"-") == 0) {
		time.QuadPart -= (10000000ULL * seconds) + (10000000ULL * 60 * minutes) + (10000000ULL * 60 * 60 * hours) + (10000000ULL * 60 * 60 * 24 * days) + (10000000ULL * 60 * 60 * 24 * 30 * months) + (10000000ULL * 60 * 60 * 24 * 365 * years);
	}
	SetCreateTime(hFile, time, mode);
	NtClose(hFile);
}
