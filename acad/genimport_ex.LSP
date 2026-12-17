(defun C:genimportex ( / filename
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
		       last_sel
		       max_x
		       min_x
		       max_y
		       min_y
		       cent_x
		       cent_y
		       text_align
		       curr_name
		        )
 (setq ctr_list (list ))
 (setq x_list (list ))
  (setq y_list (list ))
  (setq string_ctr1 1)
  (setq string_ctr2 1) 
(if ( /= already_run T)
  (setq filename (getfiled "Âûבטנועו פאיכ" "C:\\ " "gen" (+ 16)))
  (setq filename iefilepath)
 )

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

(setq max_x (apply 'max x_list))
(setq min_x (apply 'min x_list))      
(setq max_y (apply 'max y_list))
(setq min_y (apply 'min y_list))
(setq cent_x (/ (+ max_x  min_x) 2))
(setq cent_y (/ (+ max_y  min_y) 2))
      
(command "_layer")
(command "N")
(setq curr_name (rtos (getvar "CDATE" ) 2 8))
(command curr_name)
(command "M")
(command curr_name)
(command "")  
  

(setq cur_ctr 0)
(command "_pline")  
(repeat vertexcounter
  (setq temp_point (list (nth cur_ctr x_list) (nth cur_ctr y_list)))
  (command temp_point)	
  (setq cur_ctr (1+ cur_ctr))
  
)
  (command "c")
  (command "")  

 (setq cur_ctr 0)
 (repeat vertexcounter
   (setq temp_point (list (nth cur_ctr x_list) (nth cur_ctr y_list)))
   (command "_circle")
   (command temp_point)
   (command 0.5)
   (command "")
   (setq last_sel (entlast))
   (command "-bhatch")
   (command "P")
   (command "S")
   (command "S")
   (command last_sel)
   (command "")
   (command "")
   
   (if (and ( > (nth cur_ctr x_list) cent_x) ( > (nth cur_ctr y_list) cent_y) )
    (progn
       (setq text_align "BL")
       (setq text_x  (+ (nth cur_ctr x_list) 1))
       (setq text_y  (+ (nth cur_ctr y_list) 1))
    
    )
   )
   
  (if (and ( > (nth cur_ctr x_list) cent_x) ( < (nth cur_ctr y_list) cent_y) )
    (progn
    (setq text_align "TL")
    (setq text_x  (+ (nth cur_ctr x_list) 1))
    (setq text_y  (- (nth cur_ctr y_list) 1))
    )
   )
  (if (and ( < (nth cur_ctr x_list) cent_x) ( > (nth cur_ctr y_list) cent_y) )
    (progn
    (setq text_align "BR")
    (setq text_x  (- (nth cur_ctr x_list) 1))
    (setq text_y  (+ (nth cur_ctr y_list) 1))
    )
    )
   
  (if (and ( < (nth cur_ctr x_list) cent_x) ( < (nth cur_ctr y_list) cent_y) )
   (progn
    (setq text_align "TR")
    (setq text_x  (- (nth cur_ctr x_list) 1))
    (setq text_y  (- (nth cur_ctr y_list) 1))

    )
   )
  (drawtext
       (strcat " " (rtos (+ cur_ctr 1)  2 0))
       text_x
       text_y
       text_align
       2
       0
   
  )
   

   
  (setq cur_ctr (1+ cur_ctr))
  
)
  
  
 (close file_desk )
 (menucmd "GAREAFIT.ID_afit2=~")  
 
(print)
)




       
(defun DrawText ( pText pX0 pY0 pJustify pHeight pAngle / auto_p0)

	(setq auto_p0 (list pX0 pY0))

  	(command "text")
		(command "J" pJustify)
  		(command auto_p0)
		(command pHeight)
  		(command pAngle)
  		(command pText)
  	(command "")

)
