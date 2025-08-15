(* OCaml is functional and uses list operations *)

let calculate_mean lst =
  let sum = List.fold_left (+) 0 lst in
  let size = List.length lst in
  float_of_int sum /. float_of_int size;;

let calculate_median lst =
  let sorted_list = List.sort compare lst in
  let size = List.length sorted_list in
  if size mod 2 = 1 then
    (* The median for an odd-length list is an integer, so we convert it to a float *)
    float_of_int (List.nth sorted_list (size / 2))
  else
    (* The median for an even-length list is already a float *)
    let mid1 = List.nth sorted_list (size / 2 - 1) in
    let mid2 = List.nth sorted_list (size / 2) in
    (float_of_int mid1 +. float_of_int mid2) /. 2.0;;

let calculate_mode lst =
  (* Implement mode calculation using a frequency map and list operations *)
  let sorted_list = List.sort compare lst in
  let rec group_and_count acc = function
    | [] -> acc
    | h::t ->
      let (same, rest) = List.partition (fun x -> x = h) t in
      group_and_count ((h, (List.length same) + 1) :: acc) rest in
  let counts = group_and_count [] sorted_list in
  if counts = [] then []
  else
    let max_count = List.fold_left (fun acc (_, count) -> max acc count) 0 counts in
    List.map fst (List.filter (fun (_, count) -> count = max_count && max_count > 1) counts);;


(* Test the functions *)
let data = [1; 2; 3; 4; 4; 5; 5; 5; 6; 6];;
let mean = calculate_mean data;;
let median = calculate_median data;;
let modes = calculate_mode data;;

(* Print the results *)
let () =
  Printf.printf "Mean: %.2f\n" mean;
  Printf.printf "Median: %.2f\n" median;
  Printf.printf "Mode(s): ";
  List.iter (fun x -> Printf.printf "%d " x) modes;
  if modes = [] then Printf.printf "None (or all values are unique)";
  Printf.printf "\n";;