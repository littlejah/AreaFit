(setq iefilepath "")

(setq already_run nil)

(defun genexport ( / ss1
		     slen
		     sname
		     entlist
		     vertexlist
		     vlaplineobj
		     coordinatelist
		     coordpoint
		     ctr
		     filename
		     file_desk)
 (setq ctr 0)
 (vl-load-com)
 (setq ss1 (ssget))
 (setq slen (sslength ss1))
 (setq sname (ssname ss1 0))
 (setq entlist (entget sname))
  (setq vlaplineobj (vlax-ename->vla-object sname))
 (setq vertexlist (vlax-get-property vlaplineobj 'Coordinates))
 (setq vertexlist (vlax-variant-value  vertexlist))
 (setq vertexlist (vlax-safearray->list vertexlist))
 ;(setq filename (getfiled "Âûבטנועו פאיכ" "C:\\" "gen" (+ 1 4 32)))
  (setq filename "C:\\temp.gen" )
 (setq iefilepath filename) 
 (setq file_desk (open filename "W") )
 (princ (/ (length vertexlist ) 2) file_desk)
 (repeat (/ (length vertexlist ) 2)
  (setq coordpoint (list ctr (nth (* ctr 2) vertexlist ) (nth (+ (* ctr 2) 1 ) vertexlist )))
  (print ctr file_desk)
  
  (princ (rtos (nth (* ctr 2) vertexlist ) 2 4) file_desk)
  (princ " " file_desk) 
    (princ (rtos (nth (+ (* ctr 2) 1 ) vertexlist )2 4) file_desk)
  (princ " " file_desk)
  (setq ctr (+ ctr 1))
  
  ) 
 (close file_desk)
 (setq vlaplineobj nil)
  
  )





(defun genimport ( / filename
		       file_desk
		       fileline
		       vertexcounter
		       string_ctr1
		       string_ctr2
                       cur_ctr
		       cur_x
		       cur_y
		       ctr_list
		       x_list
		       y_list
		       temp_point
		        )
 (setq ctr_list (list ""))
 (setq x_list (list ""))
  (setq y_list (list ""))
  (setq string_ctr1 1)
  (setq string_ctr2 1) 
;(setq filename (getfiled "Âûבטנועו פאיכ" "C:\\ " "gen" (+ 16)))
  (setq filename iefilepath)
 (setq file_desk (open filename "r") )
(setq fileline (read-line file_desk))
(setq vertexcounter (atoi fileline))



(repeat vertexcounter

 (setq fileline (read-line file_desk)) 

  (while (/= " " (substr fileline string_ctr2 1 ))
  (setq string_ctr2 (1+ string_ctr2))
  )

  (setq cur_ctr (atoi (substr fileline string_ctr1 (- string_ctr2 string_ctr1 ) ))) 
  (setq ctr_list (append ctr_list (list cur_ctr)))
  
  (print cur_ctr)
	 
  (setq string_ctr1 string_ctr2)
  (setq string_ctr2 (1+ string_ctr2))

 (while (/= " " (substr fileline string_ctr2 1 ))
  (setq string_ctr2 (1+ string_ctr2))
  )

  (setq cur_x (atof (substr fileline string_ctr1 (- string_ctr2 string_ctr1 ) )))
  (setq x_list (append x_list (list cur_x) ))  
(princ cur_x)
  (setq string_ctr1 string_ctr2)

(setq cur_y (atof (substr fileline string_ctr2  )) )  
(setq y_list (append y_list (list cur_y)))  
(princ cur_y)
  (setq string_ctr1 1)
  (setq string_ctr2 1) 
  
)  

(setq cur_ctr 1)
(command "_pline")  
(repeat vertexcounter
  (setq temp_point (list (nth cur_ctr x_list) (nth cur_ctr y_list)))
  (command temp_point)	
  (setq cur_ctr (1+ cur_ctr))
  
)
  (command "c")
  (command "")  


  
 (close file_desk ) 
(print)
)



(defun C:genie ( / run_prompt)

(genexport)
(setq run_prompt "area_fit.exe ")
;(setq run_prompt (strcat run_prompt iefilepath))
;(command "_start")
;(command run_prompt)
;(command " ")
(startapp run_prompt iefilepath)
(setq already_run T)
(menucmd "GAREAFIT.ID_afit2=")  


  )