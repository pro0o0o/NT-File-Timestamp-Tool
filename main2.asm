.code
GetPEB proc
	mov rax, qword ptr gs:[60h]
	ret
GetPEB endp

ProcessParame PROC
	sub rsp, 20h
	call GetPEB
	mov rax, qword ptr [rax+20h]
	add rsp, 20h
	ret
ProcessParame ENDP
end
